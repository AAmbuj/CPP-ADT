#include "BinaryHeap.hpp"

#include <functional>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::BinaryHeap;

TEST(BinaryHeap, DefaultIsEmpty) {
  BinaryHeap<int> h;
  EXPECT_TRUE(h.empty());
  EXPECT_EQ(h.size(), 0u);
}

TEST(BinaryHeap, MaxHeapPopsDescending) {
  BinaryHeap<int> h;
  for (int x : {3, 1, 4, 1, 5, 9, 2, 6}) h.push(x);
  std::vector<int> out;
  while (!h.empty()) {
    out.push_back(h.top());
    h.pop();
  }
  EXPECT_EQ(out, (std::vector<int>{9, 6, 5, 4, 3, 2, 1, 1}));
}

TEST(BinaryHeap, MinHeapWithGreater) {
  BinaryHeap<int, std::greater<int>> h;
  for (int x : {3, 1, 4, 1, 5}) h.push(x);
  EXPECT_EQ(h.top(), 1);
  h.pop();
  EXPECT_EQ(h.top(), 1);
  h.pop();
  EXPECT_EQ(h.top(), 3);
}

TEST(BinaryHeap, HeapifyFromVectorIsOn) {
  std::vector<int> items{5, 3, 8, 1, 9, 2, 7};
  BinaryHeap<int> h(items);
  EXPECT_EQ(h.size(), 7u);
  EXPECT_EQ(h.top(), 9);
  std::vector<int> out;
  while (!h.empty()) {
    out.push_back(h.top());
    h.pop();
  }
  EXPECT_EQ(out, (std::vector<int>{9, 8, 7, 5, 3, 2, 1}));
}

TEST(BinaryHeap, PopOnEmptyThrows) {
  BinaryHeap<int> h;
  EXPECT_THROW(h.pop(), std::out_of_range);
}

}  // namespace
