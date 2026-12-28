#include "top_k_heap.hpp"

#include <algorithm>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::patterns;

TEST(TopKHeap, KthLargest) {
  EXPECT_EQ(kth_largest({3, 2, 1, 5, 6, 4}, 2), 5);
  EXPECT_EQ(kth_largest({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4), 4);
  EXPECT_EQ(kth_largest({1}, 1), 1);
}

TEST(TopKHeap, KClosestPoints) {
  std::vector<std::pair<int, int>> pts{{1, 3}, {-2, 2}, {5, 8}, {0, 1}};
  auto result = k_closest_points(pts, 2);
  ASSERT_EQ(result.size(), 2u);
  // Distances²: (1,3)=10, (-2,2)=8, (5,8)=89, (0,1)=1 → closest are (0,1) and (-2,2).
  std::sort(result.begin(), result.end());
  EXPECT_EQ(result[0], std::make_pair(-2, 2));
  EXPECT_EQ(result[1], std::make_pair(0, 1));
}

TEST(TopKHeap, MedianFinderOdd) {
  MedianFinder mf;
  mf.add_num(1);
  EXPECT_DOUBLE_EQ(mf.get_median(), 1.0);
  mf.add_num(2);
  EXPECT_DOUBLE_EQ(mf.get_median(), 1.5);
  mf.add_num(3);
  EXPECT_DOUBLE_EQ(mf.get_median(), 2.0);
}
TEST(TopKHeap, MedianFinderUnsorted) {
  MedianFinder mf;
  for (int x : {5, 15, 1, 3}) mf.add_num(x);
  EXPECT_DOUBLE_EQ(mf.get_median(), 4.0);  // sorted: 1 3 5 15, median = (3+5)/2
  mf.add_num(8);
  EXPECT_DOUBLE_EQ(mf.get_median(), 5.0);  // 1 3 5 8 15
}

}  // namespace
