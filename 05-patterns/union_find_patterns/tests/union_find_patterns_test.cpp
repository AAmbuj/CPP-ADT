#include "union_find_patterns.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::patterns;

TEST(UnionFindPatterns, CountComponents) {
  EXPECT_EQ(count_components(5, {{0,1},{1,2},{3,4}}), 2);
  EXPECT_EQ(count_components(5, {{0,1},{1,2},{2,3},{3,4}}), 1);
  EXPECT_EQ(count_components(3, {}), 3);
}

TEST(UnionFindPatterns, RedundantConnection) {
  EXPECT_EQ(redundant_connection(3, {{1,2},{1,3},{2,3}}), std::make_pair(2, 3));
  EXPECT_EQ(redundant_connection(4, {{1,2},{2,3},{3,4}}), std::make_pair(-1, -1));
  EXPECT_EQ(redundant_connection(3, {{1,2},{2,3},{1,3}}), std::make_pair(1, 3));
}

TEST(UnionFindPatterns, NumIslandsDSU) {
  EXPECT_EQ(num_islands_dsu({{'1','1','0'},
                              {'0','1','0'},
                              {'0','0','1'}}), 2);
  EXPECT_EQ(num_islands_dsu({{'1','0','1'},
                              {'0','0','0'},
                              {'1','0','1'}}), 4);
  EXPECT_EQ(num_islands_dsu({{'0'}}), 0);
  EXPECT_EQ(num_islands_dsu({{'1'}}), 1);
}

}  // namespace
