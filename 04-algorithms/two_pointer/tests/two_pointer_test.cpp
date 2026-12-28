#include "two_pointer.hpp"

#include <algorithm>

#include <gtest/gtest.h>

namespace {

namespace tp = cppadt::two_pointer;

TEST(TwoPointer, TwoSumSorted) {
  std::vector<int> a{-3, -1, 0, 2, 4, 5, 7};
  auto pairs = tp::two_sum_sorted(a, 4);
  // Pairs: (-3,7), (-1,5), (0,4) — returned in outward-in order.
  EXPECT_EQ(pairs.size(), 3u);
  EXPECT_EQ(pairs[0], std::make_pair(-3, 7));
  EXPECT_EQ(pairs[1], std::make_pair(-1, 5));
  EXPECT_EQ(pairs[2], std::make_pair(0, 4));
}
TEST(TwoPointer, TwoSumNoPair) {
  EXPECT_TRUE(tp::two_sum_sorted({1, 3, 5}, 10).empty());
}
TEST(TwoPointer, TwoSumDuplicates) {
  // {1,3} and {2,2} both sum to 4; {2,2} is counted once despite two 2s.
  auto pairs = tp::two_sum_sorted({1, 2, 2, 3}, 4);
  EXPECT_EQ(pairs.size(), 2u);
  EXPECT_EQ(pairs[0], std::make_pair(1, 3));
  EXPECT_EQ(pairs[1], std::make_pair(2, 2));
}

TEST(TwoPointer, Reverse) {
  std::vector<int> a{1, 2, 3, 4, 5};
  tp::reverse(a);
  EXPECT_EQ(a, (std::vector<int>{5, 4, 3, 2, 1}));
  std::vector<int> one{42};
  tp::reverse(one);
  EXPECT_EQ(one[0], 42);
}

TEST(SlidingWindow, MaxSumSubarrayK) {
  EXPECT_EQ(tp::max_sum_subarray_k({2, 1, 5, 1, 3, 2}, 3), 9LL);  // [5,1,3]
  EXPECT_EQ(tp::max_sum_subarray_k({1, 2, 3}, 3), 6LL);
  EXPECT_EQ(tp::max_sum_subarray_k({1}, 2), 0LL);  // k > size
}

TEST(SlidingWindow, LongestKDistinct) {
  EXPECT_EQ(tp::longest_k_distinct("eceba", 2), 3u);  // "ece"
  EXPECT_EQ(tp::longest_k_distinct("aa", 1), 2u);
  EXPECT_EQ(tp::longest_k_distinct("", 2), 0u);
}

TEST(SlidingWindow, LongestUniqueSubstring) {
  EXPECT_EQ(tp::longest_unique_substring("abcabcbb"), 3u);  // "abc"
  EXPECT_EQ(tp::longest_unique_substring("bbbbb"), 1u);
  EXPECT_EQ(tp::longest_unique_substring("pwwkew"), 3u);    // "wke"
  EXPECT_EQ(tp::longest_unique_substring(""), 0u);
}

TEST(SlidingWindow, MinSubarraySum) {
  EXPECT_EQ(tp::min_subarray_sum({2, 3, 1, 2, 4, 3}, 7), 2u);  // [4,3]
  EXPECT_EQ(tp::min_subarray_sum({1, 1, 1, 1, 1}, 11), 0u);    // impossible
  EXPECT_EQ(tp::min_subarray_sum({1, 4, 4}, 4), 1u);
}

}  // namespace
