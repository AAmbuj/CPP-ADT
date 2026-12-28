#include "recursion.hpp"

#include <cstddef>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::complexity;

// ── Fibonacci: three implementations must agree ───────────────────────────────
TEST(Recursion, FibonacciAllVariantsAgree) {
  const long long expected[] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
  for (int n = 0; n <= 10; ++n) {
    EXPECT_EQ(fib_iter(n), expected[n]) << "fib_iter(" << n << ")";
    EXPECT_EQ(fib_memo(n), expected[n]) << "fib_memo(" << n << ")";
    EXPECT_EQ(fib_naive(n), expected[n]) << "fib_naive(" << n << ")";
  }
}
TEST(Recursion, FibLarge) {
  // Only test memoized and iterative for large n (naive is exponential).
  EXPECT_EQ(fib_iter(40), 102334155LL);
  EXPECT_EQ(fib_memo(40), 102334155LL);
}

// ── Fast exponentiation: T(n) = T(n/2) + O(1) → O(log n) ────────────────────
TEST(Recursion, PowerFast) {
  EXPECT_EQ(power(2, 0),  1LL);
  EXPECT_EQ(power(2, 1),  2LL);
  EXPECT_EQ(power(2, 10), 1024LL);
  EXPECT_EQ(power(3, 5),  243LL);
  EXPECT_EQ(power(7, 4),  2401LL);
}

// ── Recursive binary search ───────────────────────────────────────────────────
TEST(Recursion, BinSearch) {
  std::vector<int> a{1, 3, 5, 7, 9, 11};
  EXPECT_EQ(*bin_search(a, 7), 3u);
  EXPECT_EQ(*bin_search(a, 1), 0u);
  EXPECT_EQ(*bin_search(a, 11), 5u);
  EXPECT_FALSE(bin_search(a, 4).has_value());
  EXPECT_FALSE(bin_search({}, 1).has_value());
}

// ── Tower of Hanoi: 2^n - 1 moves ────────────────────────────────────────────
TEST(Recursion, HanoiMoveCount) {
  EXPECT_EQ(hanoi(0).size(), 0u);
  EXPECT_EQ(hanoi(1).size(), 1u);   // 2^1-1 = 1
  EXPECT_EQ(hanoi(3).size(), 7u);   // 2^3-1 = 7
  EXPECT_EQ(hanoi(4).size(), 15u);  // 2^4-1 = 15
}
TEST(Recursion, HanoiCorrectness) {
  // For n=2: move A→B, A→C, B→C
  auto m = hanoi(2);
  EXPECT_EQ(m[0], std::make_pair('A', 'B'));
  EXPECT_EQ(m[1], std::make_pair('A', 'C'));
  EXPECT_EQ(m[2], std::make_pair('B', 'C'));
}

// ── Flatten ───────────────────────────────────────────────────────────────────
TEST(Recursion, FlattenNestedVectors) {
  EXPECT_EQ(flatten<int>({{1, 2}, {3}, {4, 5, 6}}),
            (std::vector<int>{1, 2, 3, 4, 5, 6}));
  EXPECT_TRUE(flatten<int>({}).empty());
}

// ── Stair climbing: same recurrence as Fibonacci ─────────────────────────────
TEST(Recursion, StairWays) {
  EXPECT_EQ(stair_ways(0), 1LL);
  EXPECT_EQ(stair_ways(1), 1LL);
  EXPECT_EQ(stair_ways(2), 2LL);
  EXPECT_EQ(stair_ways(5), 8LL);
  EXPECT_EQ(stair_ways(10), 89LL);
}

}  // namespace
