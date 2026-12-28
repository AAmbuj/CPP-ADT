#include "lambdas.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── Capture modes ─────────────────────────────────────────────────────────────
TEST(Lambdas, CaptureByValue) {
  int x = 10;
  auto f = [x]() { return x; };
  x = 99;          // modifying x after capture has no effect on the closure
  EXPECT_EQ(f(), 10);
}
TEST(Lambdas, CaptureByReference) {
  int x = 10;
  auto f = [&x]() { return x; };
  x = 99;           // closure reads the current value
  EXPECT_EQ(f(), 99);
}
TEST(Lambdas, CaptureAndMutate) {
  int count = 0;
  auto inc = [&count]() { ++count; };
  inc(); inc(); inc();
  EXPECT_EQ(count, 3);
}

// ── Generic lambda ────────────────────────────────────────────────────────────
TEST(Lambdas, GenericLambda) {
  auto add = [](auto a, auto b) { return a + b; };
  EXPECT_EQ(add(1, 2), 3);
  EXPECT_DOUBLE_EQ(add(1.5, 2.5), 4.0);
  EXPECT_EQ(add(std::string("foo"), std::string("bar")), "foobar");
}

// ── Higher-order utilities ────────────────────────────────────────────────────
TEST(Lambdas, MapVec) {
  auto result = map_vec<int>({1, 2, 3, 4}, [](int x) { return x * x; });
  EXPECT_EQ(result, (std::vector<int>{1, 4, 9, 16}));
}
TEST(Lambdas, FilterVec) {
  auto evens = filter_vec<int>({1, 2, 3, 4, 5, 6}, [](int x) { return x % 2 == 0; });
  EXPECT_EQ(evens, (std::vector<int>{2, 4, 6}));
}
TEST(Lambdas, FoldLeft) {
  int sum = fold_left<int>({1, 2, 3, 4, 5}, 0, [](int a, int b) { return a + b; });
  EXPECT_EQ(sum, 15);
  // fold_left implements left-associative concat: "((((a+b)+c)+d)+e)"
  std::string cat = fold_left<std::string>({"a", "b", "c"}, "",
                                            [](std::string acc, std::string s) {
                                              return acc + s;
                                            });
  EXPECT_EQ(cat, "abc");
}
TEST(Lambdas, SortBy) {
  std::vector<std::string> words{"banana", "kiwi", "apple", "fig"};
  sort_by(words, [](const std::string& s) { return s.size(); });
  EXPECT_EQ(words[0], "fig");   // shortest first
  EXPECT_EQ(words[3], "banana");
}

// ── Memoize ──────────────────────────────────────────────────────────────────
TEST(Lambdas, MemoizeCallsCacheOnRepeat) {
  int call_count = 0;
  std::function<int(int)> expensive = [&call_count](int x) {
    ++call_count;
    return x * x;
  };
  auto memo_sq = memoize(expensive);
  EXPECT_EQ(memo_sq(4), 16);
  EXPECT_EQ(call_count, 1);
  EXPECT_EQ(memo_sq(4), 16);   // cache hit
  EXPECT_EQ(call_count, 1);    // no extra call
  EXPECT_EQ(memo_sq(5), 25);
  EXPECT_EQ(call_count, 2);
}

// ── Compose ──────────────────────────────────────────────────────────────────
TEST(Lambdas, ComposeAppliesInnerFirst) {
  auto double_then_inc = compose([](int x) { return x + 1; },
                                  [](int x) { return x * 2; });
  EXPECT_EQ(double_then_inc(3), 7);  // (3*2)+1 = 7
}

// ── std::function type erasure ────────────────────────────────────────────────
TEST(Lambdas, StdFunctionWrapsLambda) {
  std::function<int(int, int)> add = [](int a, int b) { return a + b; };
  EXPECT_EQ(add(3, 4), 7);
  // Reassign to a different callable — type stays the same.
  add = [](int a, int b) { return a * b; };
  EXPECT_EQ(add(3, 4), 12);
}

}  // namespace
