#include "dp_patterns.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::patterns;

TEST(DPPatterns, HouseRobber) {
  EXPECT_EQ(house_robber({1, 2, 3, 1}), 4);
  EXPECT_EQ(house_robber({2, 7, 9, 3, 1}), 12);
  EXPECT_EQ(house_robber({0}), 0);
}

TEST(DPPatterns, HouseRobberCircular) {
  EXPECT_EQ(house_robber_circular({2, 3, 2}), 3);
  EXPECT_EQ(house_robber_circular({1, 2, 3, 1}), 4);
  EXPECT_EQ(house_robber_circular({1, 2, 3}), 3);
  EXPECT_EQ(house_robber_circular({5}), 5);
}

TEST(DPPatterns, WordBreak) {
  EXPECT_TRUE(word_break("leetcode", {"leet", "code"}));
  EXPECT_TRUE(word_break("applepenapple", {"apple", "pen"}));
  EXPECT_FALSE(word_break("catsandog", {"cats", "dog", "sand", "and", "cat"}));
}

TEST(DPPatterns, CountPalindromicSubstrings) {
  EXPECT_EQ(count_palindromic_substrings("abc"), 3);
  EXPECT_EQ(count_palindromic_substrings("aaa"), 6);  // a,a,a,aa,aa,aaa
  EXPECT_EQ(count_palindromic_substrings("racecar"), 10);
}

TEST(DPPatterns, DecodeWays) {
  EXPECT_EQ(decode_ways("12"), 2);
  EXPECT_EQ(decode_ways("226"), 3);
  EXPECT_EQ(decode_ways("06"), 0);
  EXPECT_EQ(decode_ways("10"), 1);
  EXPECT_EQ(decode_ways("0"), 0);
  EXPECT_EQ(decode_ways("1"), 1);
}

}  // namespace
