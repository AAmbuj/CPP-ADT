#include "type_erasure.hpp"

#include <string>
#include <type_traits>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::advanced;

// ── AnyCallable ───────────────────────────────────────────────────────────────
TEST(AnyCallable, WrapLambda) {
  AnyCallable<int(int)> f = [](int x) { return x * 2; };
  EXPECT_TRUE(static_cast<bool>(f));
  EXPECT_EQ(f(5), 10);
}
TEST(AnyCallable, WrapFunctor) {
  struct Adder { int n; int operator()(int x) const { return x + n; } };
  AnyCallable<int(int)> f = Adder{7};
  EXPECT_EQ(f(3), 10);
}
TEST(AnyCallable, WrapFreeFunctionViaLambda) {
  AnyCallable<std::string(std::string)> f = [](std::string s) { return s + "!"; };
  EXPECT_EQ(f("hello"), "hello!");
}
TEST(AnyCallable, MoveTransfersOwnership) {
  AnyCallable<int(int)> a = [](int x) { return x * 3; };
  AnyCallable<int(int)> b = std::move(a);
  EXPECT_FALSE(static_cast<bool>(a));  // a gave up its impl
  EXPECT_EQ(b(4), 12);
}
TEST(AnyCallable, Reassign) {
  AnyCallable<int(int)> f = [](int x) { return x + 1; };
  EXPECT_EQ(f(1), 2);
  f = [](int x) { return x * 10; };  // replace underlying callable
  EXPECT_EQ(f(1), 10);
}
TEST(AnyCallable, NonCopyable) {
  EXPECT_FALSE((std::is_copy_constructible_v<AnyCallable<int(int)>>));
  EXPECT_TRUE ((std::is_move_constructible_v<AnyCallable<int(int)>>));
}

// ── TypeList ──────────────────────────────────────────────────────────────────
using MyList = TypeList<int, double, std::string, float>;

TEST(TypeList, Size) {
  static_assert(MyList::size == 4, "");
  EXPECT_EQ(MyList::size, 4u);
  static_assert(TypeList<>::size == 0, "");
}
TEST(TypeList, TypeAt) {
  static_assert(std::is_same_v<TypeAt_t<0, MyList>, int>, "");
  static_assert(std::is_same_v<TypeAt_t<2, MyList>, std::string>, "");
  static_assert(std::is_same_v<TypeAt_t<3, MyList>, float>, "");
  SUCCEED();  // compile-time checks passed
}
TEST(TypeList, Contains) {
  static_assert(TypeContains_v<int, MyList>, "");
  static_assert(TypeContains_v<std::string, MyList>, "");
  static_assert(!TypeContains_v<char, MyList>, "");
  SUCCEED();
}

}  // namespace
