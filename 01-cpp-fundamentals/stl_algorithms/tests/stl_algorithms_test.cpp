#include "stl_algorithms.hpp"

#include <algorithm>
#include <numeric>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── nth_element / partial_sort ────────────────────────────────────────────────
TEST(STLAlgorithms, KSmallestUnsorted) {
  auto result = k_smallest_unsorted(std::vector<int>{5, 1, 8, 3, 9, 2, 7}, 3u);
  std::sort(result.begin(), result.end());
  EXPECT_EQ(result, (std::vector<int>{1, 2, 3}));
}
TEST(STLAlgorithms, KSmallestSorted) {
  auto result = k_smallest_sorted(std::vector<int>{5, 1, 8, 3, 9, 2, 7}, 3u);
  EXPECT_EQ(result, (std::vector<int>{1, 2, 3}));  // already in order
}
TEST(STLAlgorithms, KLargerThanSize) {
  auto result = k_smallest_sorted(std::vector<int>{3, 1, 2}, 10u);
  EXPECT_EQ(result.size(), 3u);
}

// ── stable_partition_copy ─────────────────────────────────────────────────────
TEST(STLAlgorithms, StablePartitionPreservesOrder) {
  auto [evens, odds] = stable_partition_copy<int>(
      {1, 2, 3, 4, 5, 6}, [](int x) { return x % 2 == 0; });
  EXPECT_EQ(evens, (std::vector<int>{2, 4, 6}));
  EXPECT_EQ(odds, (std::vector<int>{1, 3, 5}));
}

// ── next_permutation ──────────────────────────────────────────────────────────
TEST(STLAlgorithms, AllPermutations) {
  auto perms = all_permutations(std::vector<int>{1, 2, 3});
  EXPECT_EQ(perms.size(), 6u);
  EXPECT_EQ(perms.front(), (std::vector<int>{1, 2, 3}));
  EXPECT_EQ(perms.back(),  (std::vector<int>{3, 2, 1}));
}
TEST(STLAlgorithms, NextPermutationIsLexicographic) {
  std::vector<int> v{1, 2, 3};
  std::next_permutation(v.begin(), v.end());
  EXPECT_EQ(v, (std::vector<int>{1, 3, 2}));
}

// ── rotate ────────────────────────────────────────────────────────────────────
TEST(STLAlgorithms, RotateLeft) {
  EXPECT_EQ(rotate_left(std::vector<int>{1,2,3,4,5}, 2u), (std::vector<int>{3,4,5,1,2}));
  EXPECT_EQ(rotate_left(std::vector<int>{1,2,3}, 0u), (std::vector<int>{1,2,3}));
  EXPECT_EQ(rotate_left(std::vector<int>{1,2,3}, 3u), (std::vector<int>{1,2,3}));
}

// ── partial_sum / inner_product ───────────────────────────────────────────────
TEST(STLAlgorithms, PrefixSumAt) {
  EXPECT_EQ(prefix_sum_at(std::vector<int>{1,2,3,4,5}, 2u), 6);  // 1+2+3
  EXPECT_EQ(prefix_sum_at(std::vector<int>{1,2,3,4,5}, 0u), 1);
}
TEST(STLAlgorithms, DotProduct) {
  EXPECT_EQ(dot_product(std::vector<int>{1,2,3}, std::vector<int>{4,5,6}), 32);
}

// ── sorted range: equal_range / merge ────────────────────────────────────────
TEST(STLAlgorithms, CountSorted) {
  EXPECT_EQ(count_sorted({1, 2, 2, 2, 3}, 2), 3u);
  EXPECT_EQ(count_sorted({1, 2, 3}, 5), 0u);
}
TEST(STLAlgorithms, MergeSorted) {
  EXPECT_EQ(merge_sorted(std::vector<int>{1,3,5}, std::vector<int>{2,4,6}),
            (std::vector<int>{1,2,3,4,5,6}));
  EXPECT_EQ(merge_sorted(std::vector<int>{}, std::vector<int>{1,2}),
            (std::vector<int>{1,2}));
}

}  // namespace
