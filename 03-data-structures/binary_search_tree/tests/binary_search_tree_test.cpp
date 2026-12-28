#include "BinarySearchTree.hpp"

#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::BinarySearchTree;

BinarySearchTree<int> make_tree(const std::vector<int>& values) {
  BinarySearchTree<int> t;
  for (int v : values) t.insert(v);
  return t;
}

TEST(BinarySearchTree, DefaultIsEmpty) {
  BinarySearchTree<int> t;
  EXPECT_TRUE(t.empty());
  EXPECT_EQ(t.size(), 0u);
  EXPECT_FALSE(t.contains(1));
}

TEST(BinarySearchTree, InsertRejectsDuplicates) {
  BinarySearchTree<int> t;
  EXPECT_TRUE(t.insert(5));
  EXPECT_FALSE(t.insert(5));
  EXPECT_EQ(t.size(), 1u);
}

TEST(BinarySearchTree, InOrderIsSorted) {
  auto t = make_tree({5, 3, 8, 1, 4, 7, 9, 2, 6});
  EXPECT_EQ(t.in_order(), (std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9}));
  EXPECT_EQ(t.min(), 1);
  EXPECT_EQ(t.max(), 9);
}

TEST(BinarySearchTree, Contains) {
  auto t = make_tree({5, 3, 8});
  EXPECT_TRUE(t.contains(3));
  EXPECT_TRUE(t.contains(8));
  EXPECT_FALSE(t.contains(100));
}

TEST(BinarySearchTree, EraseLeaf) {
  auto t = make_tree({5, 3, 8, 1});
  EXPECT_TRUE(t.erase(1));
  EXPECT_FALSE(t.contains(1));
  EXPECT_EQ(t.in_order(), (std::vector<int>{3, 5, 8}));
}

TEST(BinarySearchTree, EraseNodeWithOneChild) {
  auto t = make_tree({5, 3, 8, 7});  // 8 has only a left child (7)
  EXPECT_TRUE(t.erase(8));
  EXPECT_EQ(t.in_order(), (std::vector<int>{3, 5, 7}));
}

TEST(BinarySearchTree, EraseNodeWithTwoChildren) {
  auto t = make_tree({5, 3, 8, 1, 4, 7, 9});
  EXPECT_TRUE(t.erase(3));  // 3 has children 1 and 4
  EXPECT_EQ(t.in_order(), (std::vector<int>{1, 4, 5, 7, 8, 9}));
  EXPECT_TRUE(t.erase(5));  // erase the root (two children)
  EXPECT_EQ(t.in_order(), (std::vector<int>{1, 4, 7, 8, 9}));
}

TEST(BinarySearchTree, EraseMissingReturnsFalse) {
  auto t = make_tree({5, 3, 8});
  EXPECT_FALSE(t.erase(42));
  EXPECT_EQ(t.size(), 3u);
}

TEST(BinarySearchTree, CopyIsDeep) {
  auto a = make_tree({5, 3, 8});
  BinarySearchTree<int> b = a;
  b.insert(1);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_EQ(b.size(), 4u);
  EXPECT_FALSE(a.contains(1));
}

TEST(BinarySearchTree, MoveTransfersOwnership) {
  auto a = make_tree({5, 3, 8});
  BinarySearchTree<int> b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_TRUE(a.empty());
}

}  // namespace
