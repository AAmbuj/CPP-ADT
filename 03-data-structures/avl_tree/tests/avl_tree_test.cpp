#include "AVLTree.hpp"

#include <algorithm>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::AVLTree;

TEST(AVLTree, InsertKeepsSortedAndBalanced) {
  AVLTree<int> t;
  for (int i = 0; i < 1000; ++i) t.insert(i);  // sorted input: worst case for a plain BST
  EXPECT_EQ(t.size(), 1000u);
  EXPECT_TRUE(t.is_balanced());
  EXPECT_LT(t.height(), 20);  // ~log2(1000) ≈ 10, nowhere near 1000

  std::vector<int> expected(1000);
  for (int i = 0; i < 1000; ++i) expected[i] = i;
  EXPECT_EQ(t.in_order(), expected);
}

TEST(AVLTree, RejectsDuplicates) {
  AVLTree<int> t;
  EXPECT_TRUE(t.insert(10));
  EXPECT_FALSE(t.insert(10));
  EXPECT_EQ(t.size(), 1u);
}

TEST(AVLTree, EraseKeepsBalancedAndSorted) {
  AVLTree<int> t;
  for (int i = 0; i < 500; ++i) t.insert(i);
  for (int i = 0; i < 500; i += 2) EXPECT_TRUE(t.erase(i));  // remove evens
  EXPECT_EQ(t.size(), 250u);
  EXPECT_TRUE(t.is_balanced());
  for (int i = 0; i < 500; ++i) {
    EXPECT_EQ(t.contains(i), (i % 2 == 1));
  }
  auto order = t.in_order();
  EXPECT_TRUE(std::is_sorted(order.begin(), order.end()));
}

TEST(AVLTree, EraseMissingReturnsFalse) {
  AVLTree<int> t;
  t.insert(1);
  t.insert(2);
  EXPECT_FALSE(t.erase(99));
  EXPECT_EQ(t.size(), 2u);
}

TEST(AVLTree, CopyIsDeep) {
  AVLTree<int> a;
  for (int i = 0; i < 10; ++i) a.insert(i);
  AVLTree<int> b = a;
  b.insert(100);
  EXPECT_EQ(a.size(), 10u);
  EXPECT_EQ(b.size(), 11u);
  EXPECT_FALSE(a.contains(100));
  EXPECT_TRUE(b.is_balanced());
}

TEST(AVLTree, MoveTransfersOwnership) {
  AVLTree<int> a;
  for (int i = 0; i < 10; ++i) a.insert(i);
  AVLTree<int> b = std::move(a);
  EXPECT_EQ(b.size(), 10u);
  EXPECT_TRUE(a.empty());
}

}  // namespace
