#include "divide_conquer.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::algorithms;

TEST(DivideConquer, QuickSelect) {
  EXPECT_EQ(quick_select({3, 2, 1, 5, 6, 4}, 2), 2);
  EXPECT_EQ(quick_select({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4), 3);
  EXPECT_EQ(quick_select({1}, 1), 1);
  EXPECT_EQ(quick_select({7, 4, 6, 3, 9, 1}, 1), 1);
  EXPECT_EQ(quick_select({7, 4, 6, 3, 9, 1}, 6), 9);
}

TEST(DivideConquer, CountInversions) {
  EXPECT_EQ(count_inversions({2, 4, 1, 3, 5}), 3LL);  // (2,1),(4,1),(4,3)
  EXPECT_EQ(count_inversions({1, 2, 3, 4}), 0LL);
  EXPECT_EQ(count_inversions({4, 3, 2, 1}), 6LL);     // all pairs
  EXPECT_EQ(count_inversions({1}), 0LL);
}

TEST(DivideConquer, MaxSubarrayDC) {
  EXPECT_EQ(max_subarray_dc({-2, 1, -3, 4, -1, 2, 1, -5, 4}), 6);
  EXPECT_EQ(max_subarray_dc({1}), 1);
  EXPECT_EQ(max_subarray_dc({-1, -2, -3}), -1);
  EXPECT_EQ(max_subarray_dc({5, 4, -1, 7, 8}), 23);
}

TEST(DivideConquer, MajorityElement) {
  EXPECT_EQ(majority_element({3, 2, 3}), 3);
  EXPECT_EQ(majority_element({2, 2, 1, 1, 1, 2, 2}), 2);
  EXPECT_EQ(majority_element({1}), 1);
}

TEST(DivideConquer, PowDC) {
  EXPECT_DOUBLE_EQ(pow_dc(2.0, 10), 1024.0);
  EXPECT_DOUBLE_EQ(pow_dc(2.0, 0), 1.0);
  EXPECT_NEAR(pow_dc(2.0, -2), 0.25, 1e-9);
  EXPECT_DOUBLE_EQ(pow_dc(3.0, 5), 243.0);
}

}  // namespace
