#include "bfs_patterns.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::patterns;

// ── shortest path binary matrix ───────────────────────────────────────────────
TEST(BFSPatterns, ShortestPathBinaryMatrix) {
  EXPECT_EQ(shortest_path_binary_matrix({{0, 1}, {1, 0}}), 2);
  EXPECT_EQ(shortest_path_binary_matrix({{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}), 4);
  EXPECT_EQ(shortest_path_binary_matrix({{1, 0, 0}, {1, 1, 0}, {1, 1, 0}}), -1);
  EXPECT_EQ(shortest_path_binary_matrix({{0}}), 1);
}

// ── num islands ───────────────────────────────────────────────────────────────
TEST(BFSPatterns, NumIslands) {
  EXPECT_EQ(num_islands({{'1','1','1','1','0'},
                          {'1','1','0','1','0'},
                          {'1','1','0','0','0'},
                          {'0','0','0','0','0'}}), 1);
  EXPECT_EQ(num_islands({{'1','1','0','0','0'},
                          {'1','1','0','0','0'},
                          {'0','0','1','0','0'},
                          {'0','0','0','1','1'}}), 3);
  EXPECT_EQ(num_islands({{'0'}}), 0);
}

// ── rotting oranges ───────────────────────────────────────────────────────────
TEST(BFSPatterns, OrangesRotting) {
  EXPECT_EQ(oranges_rotting({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}), 4);
  EXPECT_EQ(oranges_rotting({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}), -1);
  EXPECT_EQ(oranges_rotting({{0, 2}}), 0);
  EXPECT_EQ(oranges_rotting({{1}}), -1);
}

}  // namespace
