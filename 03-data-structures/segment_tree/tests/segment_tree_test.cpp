#include "SegmentTree.hpp"

#include <algorithm>
#include <limits>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::SegmentTree;

TEST(SegmentTree, SumQueries) {
  std::vector<int> data{1, 2, 3, 4, 5};
  SegmentTree<int> tree(data);  // default: sum with identity 0
  EXPECT_EQ(tree.query(0, 4), 15);
  EXPECT_EQ(tree.query(1, 3), 9);
  EXPECT_EQ(tree.query(2, 2), 3);
}

TEST(SegmentTree, PointUpdate) {
  std::vector<int> data{1, 2, 3, 4, 5};
  SegmentTree<int> tree(data);
  tree.update(2, 10);  // data becomes {1,2,10,4,5}
  EXPECT_EQ(tree.query(0, 4), 22);
  EXPECT_EQ(tree.query(2, 2), 10);
  EXPECT_EQ(tree.query(0, 2), 13);
}

TEST(SegmentTree, MatchesBruteForce) {
  std::vector<int> data{5, 1, 8, 3, 9, 2, 7, 4};
  SegmentTree<int> tree(data);
  for (std::size_t l = 0; l < data.size(); ++l) {
    for (std::size_t r = l; r < data.size(); ++r) {
      int expected = 0;
      for (std::size_t k = l; k <= r; ++k) expected += data[k];
      EXPECT_EQ(tree.query(l, r), expected) << "range [" << l << "," << r << "]";
    }
  }
}

TEST(SegmentTree, MaxWithCustomCombine) {
  struct Max {
    int operator()(int a, int b) const { return std::max(a, b); }
  };
  std::vector<int> data{5, 1, 8, 3, 9, 2};
  SegmentTree<int, Max> tree(data, std::numeric_limits<int>::min(), Max{});
  EXPECT_EQ(tree.query(0, 5), 9);
  EXPECT_EQ(tree.query(0, 1), 5);
  tree.update(1, 100);
  EXPECT_EQ(tree.query(0, 1), 100);
}

}  // namespace
