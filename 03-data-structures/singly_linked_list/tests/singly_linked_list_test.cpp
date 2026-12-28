#include "SinglyLinkedList.hpp"

#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::SinglyLinkedList;

template <typename T>
std::vector<T> to_vector(SinglyLinkedList<T>& list) {
  std::vector<T> out;
  for (const T& v : list) out.push_back(v);
  return out;
}

TEST(SinglyLinkedList, DefaultIsEmpty) {
  SinglyLinkedList<int> list;
  EXPECT_TRUE(list.empty());
  EXPECT_EQ(list.size(), 0u);
}

TEST(SinglyLinkedList, PushBackKeepsOrder) {
  SinglyLinkedList<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2, 3}));
  EXPECT_EQ(list.front(), 1);
  EXPECT_EQ(list.back(), 3);
}

TEST(SinglyLinkedList, PushFrontReversesOrder) {
  SinglyLinkedList<int> list;
  list.push_front(1);
  list.push_front(2);
  list.push_front(3);
  EXPECT_EQ(to_vector(list), (std::vector<int>{3, 2, 1}));
}

TEST(SinglyLinkedList, PopFront) {
  SinglyLinkedList<int> list{10, 20, 30};
  list.pop_front();
  EXPECT_EQ(list.front(), 20);
  EXPECT_EQ(list.size(), 2u);
  list.pop_front();
  list.pop_front();
  EXPECT_TRUE(list.empty());
  EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(SinglyLinkedList, Reverse) {
  SinglyLinkedList<int> list{1, 2, 3, 4};
  list.reverse();
  EXPECT_EQ(to_vector(list), (std::vector<int>{4, 3, 2, 1}));
  EXPECT_EQ(list.front(), 4);
  EXPECT_EQ(list.back(), 1);
  list.push_back(0);  // tail must still be correct after reverse
  EXPECT_EQ(list.back(), 0);
}

TEST(SinglyLinkedList, Contains) {
  SinglyLinkedList<std::string> list{"a", "b", "c"};
  EXPECT_TRUE(list.contains("b"));
  EXPECT_FALSE(list.contains("z"));
}

TEST(SinglyLinkedList, CopyIsDeep) {
  SinglyLinkedList<int> a{1, 2, 3};
  SinglyLinkedList<int> b = a;
  b.push_back(4);
  EXPECT_EQ(a.size(), 3u);
  EXPECT_EQ(b.size(), 4u);
}

TEST(SinglyLinkedList, MoveTransfersOwnership) {
  SinglyLinkedList<int> a{1, 2, 3};
  SinglyLinkedList<int> b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_TRUE(a.empty());
}

}  // namespace
