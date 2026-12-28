#include "design_patterns.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::interview;

// ── Observer ──────────────────────────────────────────────────────────────────
TEST(Observer, NotifiesAllSubscribers) {
  Subject<int> source;
  int a = 0, b = 0;
  source.subscribe([&a](const int& v) { a += v; });
  source.subscribe([&b](const int& v) { b += v; });
  source.notify(5);
  source.notify(3);
  EXPECT_EQ(a, 8);
  EXPECT_EQ(b, 8);
}
TEST(Observer, UnsubscribeStopsDelivery) {
  Subject<std::string> src;
  int count = 0;
  int id = src.subscribe([&count](const std::string&) { ++count; });
  src.notify("a");
  src.unsubscribe(id);
  src.notify("b");
  EXPECT_EQ(count, 1);
}
TEST(Observer, NoSubscribersNoEffect) {
  Subject<int> src;
  EXPECT_NO_THROW(src.notify(42));
}

// ── Factory ───────────────────────────────────────────────────────────────────
struct Shape { virtual std::string name() const = 0; virtual ~Shape() = default; };
struct Circle : Shape { std::string name() const override { return "circle"; } };
struct Square : Shape { std::string name() const override { return "square"; } };

TEST(Factory, CreatesRegisteredTypes) {
  Factory<Shape> f;
  f.register_type("circle", [] { return std::make_unique<Circle>(); });
  f.register_type("square", [] { return std::make_unique<Square>(); });
  EXPECT_EQ(f.create("circle")->name(), "circle");
  EXPECT_EQ(f.create("square")->name(), "square");
}
TEST(Factory, UnknownKeyReturnsNull) {
  Factory<Shape> f;
  EXPECT_EQ(f.create("triangle"), nullptr);
}
TEST(Factory, HasChecksRegistration) {
  Factory<Shape> f;
  f.register_type("x", [] { return std::make_unique<Circle>(); });
  EXPECT_TRUE(f.has("x"));
  EXPECT_FALSE(f.has("y"));
}

// ── Strategy ──────────────────────────────────────────────────────────────────
TEST(Strategy, SwapAlgorithmAtRuntime) {
  Processor<int, int> proc([](const int& x) { return x * 2; });
  EXPECT_EQ(proc.process(5), 10);
  proc.set_algorithm([](const int& x) { return x + 100; });
  EXPECT_EQ(proc.process(5), 105);
}
TEST(Strategy, LambdaAsSortStrategy) {
  Processor<std::vector<int>, std::vector<int>> sorter(
      [](const std::vector<int>& v) {
        auto r = v;
        std::sort(r.begin(), r.end());
        return r;
      });
  EXPECT_EQ(sorter.process({3, 1, 2}), (std::vector<int>{1, 2, 3}));
}

// ── Builder ───────────────────────────────────────────────────────────────────
TEST(Builder, FluentInterface) {
  QueryBuilder qb;
  Query q = qb.from("users")
               .where("age > 18")
               .select({"id", "name"})
               .limit(10)
               .build();
  EXPECT_EQ(q.table, "users");
  EXPECT_EQ(q.condition, "age > 18");
  EXPECT_EQ(q.columns, (std::vector<std::string>{"id", "name"}));
  EXPECT_EQ(q.limit, 10);
}
TEST(Builder, BuildResetsState) {
  QueryBuilder qb;
  qb.from("a").build();
  Query q2 = qb.from("b").build();
  EXPECT_EQ(q2.table, "b");
}
TEST(Builder, DefaultsAreClean) {
  Query q = QueryBuilder{}.from("t").build();
  EXPECT_TRUE(q.columns.empty());
  EXPECT_EQ(q.limit, 0);
}

}  // namespace
