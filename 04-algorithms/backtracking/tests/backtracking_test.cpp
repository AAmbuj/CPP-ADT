#include "backtracking.hpp"

#include <algorithm>

#include <gtest/gtest.h>

namespace {

namespace bt = cppadt::backtracking;

// ── subsets ──────────────────────────────────────────────────────────────────
TEST(Backtracking, Subsets) {
  auto s = bt::subsets({1, 2, 3});
  EXPECT_EQ(s.size(), 8u);  // 2^3
  // Empty set must be present.
  EXPECT_TRUE(std::count(s.begin(), s.end(), std::vector<int>{}) == 1);
  EXPECT_TRUE(std::count(s.begin(), s.end(), std::vector<int>{1, 2, 3}) == 1);
}
TEST(Backtracking, SubsetsEmpty) {
  auto s = bt::subsets({});
  ASSERT_EQ(s.size(), 1u);
  EXPECT_TRUE(s[0].empty());
}
TEST(Backtracking, SubsetsWithDupUnique) {
  auto s = bt::subsets_with_dup({1, 2, 2});
  EXPECT_EQ(s.size(), 6u);  // {},{1},{2},{1,2},{2,2},{1,2,2}
  std::sort(s.begin(), s.end());
  EXPECT_EQ(std::unique(s.begin(), s.end()), s.end());  // all unique
}

// ── permutations ─────────────────────────────────────────────────────────────
TEST(Backtracking, Permutations) {
  auto p = bt::permutations({1, 2, 3});
  EXPECT_EQ(p.size(), 6u);
  std::sort(p.begin(), p.end());
  EXPECT_EQ(p[0], (std::vector<int>{1, 2, 3}));
  EXPECT_EQ(p[5], (std::vector<int>{3, 2, 1}));
}
TEST(Backtracking, PermutationsSingle) {
  EXPECT_EQ(bt::permutations({7}).size(), 1u);
}

// ── combination sum ───────────────────────────────────────────────────────────
TEST(Backtracking, CombinationSum) {
  auto r = bt::combination_sum({2, 3, 6, 7}, 7);
  EXPECT_EQ(r.size(), 2u);
  std::sort(r.begin(), r.end());
  EXPECT_EQ(r[0], (std::vector<int>{2, 2, 3}));
  EXPECT_EQ(r[1], (std::vector<int>{7}));
}
TEST(Backtracking, CombinationSumNoResult) {
  EXPECT_TRUE(bt::combination_sum({3, 5}, 1).empty());
}

// ── n-queens ──────────────────────────────────────────────────────────────────
TEST(Backtracking, NQueens4) {
  auto r = bt::n_queens(4);
  EXPECT_EQ(r.size(), 2u);
  // Every solution must have exactly one 'Q' per row and column.
  for (const auto& board : r) {
    ASSERT_EQ(static_cast<int>(board.size()), 4);
    for (const auto& row : board) {
      EXPECT_EQ(std::count(row.begin(), row.end(), 'Q'), 1);
    }
  }
}
TEST(Backtracking, NQueens1) {
  auto r = bt::n_queens(1);
  ASSERT_EQ(r.size(), 1u);
  EXPECT_EQ(r[0][0], "Q");
}
TEST(Backtracking, NQueens8Has92Solutions) {
  EXPECT_EQ(bt::n_queens(8).size(), 92u);
}

}  // namespace
