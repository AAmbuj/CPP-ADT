#include "dp.hpp"

#include <gtest/gtest.h>

namespace {

namespace dp = cppadt::dp;

TEST(DP, MaxProfit) {
  EXPECT_EQ(dp::max_profit({7, 1, 5, 3, 6, 4}), 5);
  EXPECT_EQ(dp::max_profit({7, 6, 4, 3, 1}), 0);
  EXPECT_EQ(dp::max_profit({}), 0);
}

TEST(DP, ClimbStairs) {
  EXPECT_EQ(dp::climb_stairs(0), 1LL);
  EXPECT_EQ(dp::climb_stairs(1), 1LL);
  EXPECT_EQ(dp::climb_stairs(2), 2LL);
  EXPECT_EQ(dp::climb_stairs(5), 8LL);
  EXPECT_EQ(dp::climb_stairs(10), 89LL);
}

TEST(DP, Knapsack01) {
  EXPECT_EQ(dp::knapsack_01({1, 3, 4, 5}, {1, 4, 5, 7}, 7), 9);
  EXPECT_EQ(dp::knapsack_01({2, 3, 4}, {3, 4, 5}, 5), 7);
  EXPECT_EQ(dp::knapsack_01({}, {}, 10), 0);
}

TEST(DP, LisLength) {
  EXPECT_EQ(dp::lis_length({10, 9, 2, 5, 3, 7, 101, 18}), 4);
  EXPECT_EQ(dp::lis_length({0, 1, 0, 3, 2, 3}), 4);
  EXPECT_EQ(dp::lis_length({7, 7, 7}), 1);
  EXPECT_EQ(dp::lis_length({}), 0);
}

TEST(DP, LcsLength) {
  EXPECT_EQ(dp::lcs_length("abcde", "ace"), 3);
  EXPECT_EQ(dp::lcs_length("abc", "abc"), 3);
  EXPECT_EQ(dp::lcs_length("abc", "def"), 0);
  EXPECT_EQ(dp::lcs_length("", "abc"), 0);
}

TEST(DP, EditDistance) {
  EXPECT_EQ(dp::edit_distance("horse", "ros"), 3);
  EXPECT_EQ(dp::edit_distance("intention", "execution"), 5);
  EXPECT_EQ(dp::edit_distance("", "abc"), 3);
  EXPECT_EQ(dp::edit_distance("abc", "abc"), 0);
}

TEST(DP, CoinChange) {
  EXPECT_EQ(dp::coin_change({1, 5, 6, 9}, 11), 2);  // 5+6
  EXPECT_EQ(dp::coin_change({1, 2, 5}, 11), 3);     // 5+5+1
  EXPECT_EQ(dp::coin_change({2}, 3), -1);
  EXPECT_EQ(dp::coin_change({1}, 0), 0);
}

TEST(DP, UniquePaths) {
  EXPECT_EQ(dp::unique_paths(3, 7), 28LL);
  EXPECT_EQ(dp::unique_paths(3, 2), 3LL);
  EXPECT_EQ(dp::unique_paths(1, 1), 1LL);
}

TEST(DP, MaxCoins) {
  EXPECT_EQ(dp::max_coins({3, 1, 5, 8}), 167);
  EXPECT_EQ(dp::max_coins({1, 5}), 10);
}

}  // namespace
