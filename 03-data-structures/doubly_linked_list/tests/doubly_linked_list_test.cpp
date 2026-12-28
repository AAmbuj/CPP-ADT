#include "DoublyLinkedList.hpp"

#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::DoublyLinkedList;

template <typename T>
std::vector<T> to_vector(DoublyLinkedList<T>& list) {
  std::vector<T> out;
  for (const T& v : list) out.push_back(v);
  return out;
}

TEST(DoublyLinkedList, DefaultIsEmpty) {
  DoublyLinkedList<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0u);
}

TEST(DoublyLinkedList, PushBothEnds) {
  DoublyLinkedList<int> list;
  list.push_back(2);
  list.push_front(1);
  list.push_back(3);
  EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2, 3}));
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(DoublyLinkedList, PopBothEnds) {
  DoublyLinkedList<int> list{1, 2, 3, 4};
  list.pop_front();
  list.pop_back();
  EXPECT_EQ(to_vector(list), (std::vector<int>{2, 3}));
  list.pop_front();
  list.pop_back();
  EXPECT_TRUE(list.empty());
  EXPECT_THROW(list.pop_front(), std::out_of_range);
  EXPECT_THROW(list.pop_back(), std::out_of_range);
}

TEST(DoublyLinkedList, BidirectionalIterator) {
  DoublyLinkedList<int> list{10, 20, 30};
  auto it = list.begin();
  EXPECT_EQ(*it, 10);
  ++it;
  EXPECT_EQ(*it, 20);
  --it;  // step back
  EXPECT_EQ(*it, 10);
}

TEST(DoublyLinkedList, CopyIsDeep) {
  DoublyLinkedList<int> a{1, 2, 3};
  DoublyLinkedList<int> b = a;
  b.push_back(4);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_EQ(b.size(), 4u);
}

TEST(DoublyLinkedList, MoveTransfersOwnership) {
  DoublyLinkedList<int> a{1, 2, 3};
  DoublyLinkedList<int> b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_TRUE(a.empty());
}

}  // namespace
