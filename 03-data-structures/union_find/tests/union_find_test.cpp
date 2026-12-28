#include "UnionFind.hpp"

#include <gtest/gtest.h>

namespace {

using cppadt::UnionFind;

TEST(UnionFind, StartsFullyDisjoint) {
  UnionFind uf(5);
  EXPECT_EQ(uf.count(), 5u);
  EXPECT_FALSE(uf.connected(0, 1));
  EXPECT_EQ(uf.component_size(0), 1u);
}

TEST(UnionFind, UniteMergesComponents) {
  UnionFind uf(5);
  EXPECT_TRUE(uf.unite(0, 1));
  EXPECT_TRUE(uf.unite(1, 2));
  EXPECT_EQ(uf.count(), 3u);
  EXPECT_TRUE(uf.connected(0, 2));
  EXPECT_EQ(uf.component_size(0), 3u);
  EXPECT_FALSE(uf.connected(0, 3));
}

TEST(UnionFind, UniteSameComponentReturnsFalse) {
  UnionFind uf(3);
  EXPECT_TRUE(uf.unite(0, 1));
  EXPECT_FALSE(uf.unite(1, 0));  // already connected
  EXPECT_EQ(uf.count(), 2u);
}

TEST(UnionFind, EverythingConnected) {
  UnionFind uf(6);
  uf.unite(0, 1);
  uf.unite(2, 3);
  uf.unite(4, 5);
  uf.unite(1, 3);
  uf.unite(3, 5);
  EXPECT_EQ(uf.count(), 1u);
  EXPECT_EQ(uf.component_size(0), 6u);
  for (std::size_t i = 1; i < 6; ++i) EXPECT_TRUE(uf.connected(0, i));
}

}  // namespace
