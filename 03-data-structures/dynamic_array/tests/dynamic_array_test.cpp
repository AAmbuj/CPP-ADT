#include "DynamicArray.hpp"

#include <string>
#include <utility>

#include <gtest/gtest.h>

namespace {

using cppadt::DynamicArray;

TEST(DynamicArray, DefaultIsEmpty) {
  DynamicArray<int> a;
  EXPECT_TRUE(a.empty());
  EXPECT_EQ(a.size(), 0u);
  EXPECT_EQ(a.capacity(), 0u);
}

TEST(DynamicArray, PushBackGrowsGeometrically) {
  DynamicArray<int> a;
  for (int i = 0; i < 10; ++i) a.push_back(i);
  EXPECT_EQ(a.size(), 10u);
  EXPECT_GE(a.capacity(), a.size());
  for (int i = 0; i < 10; ++i) EXPECT_EQ(a[i], i);
}

TEST(DynamicArray, InitializerListAndAt) {
  DynamicArray<int> a{1, 2, 3, 4};
  EXPECT_EQ(a.size(), 4u);
  EXPECT_EQ(a.at(0), 1);
  EXPECT_EQ(a.at(3), 4);
  EXPECT_THROW(a.at(4), std::out_of_range);
}

TEST(DynamicArray, PopBack) {
  DynamicArray<int> a{1, 2, 3};
  a.pop_back();
  EXPECT_EQ(a.size(), 2u);
  EXPECT_EQ(a.back(), 2);
  DynamicArray<int> empty;
  EXPECT_THROW(empty.pop_back(), std::out_of_range);
}

TEST(DynamicArray, FrontBack) {
  DynamicArray<int> a{5, 6, 7};
  EXPECT_EQ(a.front(), 5);
  EXPECT_EQ(a.back(), 7);
}

TEST(DynamicArray, CopyIsDeep) {
  DynamicArray<std::string> a{"x", "y"};
  DynamicArray<std::string> b = a;
  b.push_back("z");
  EXPECT_EQ(a.size(), 2u);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_EQ(a[0], "x");
  EXPECT_EQ(b[2], "z");
}

TEST(DynamicArray, MoveTransfersOwnership) {
  DynamicArray<std::string> a{"a", "b", "c"};
  DynamicArray<std::string> b = std::move(a);
  EXPECT_EQ(b.size(), 3u);
  EXPECT_TRUE(a.empty());
}

TEST(DynamicArray, ReserveDoesNotChangeSize) {
  DynamicArray<int> a;
  a.reserve(100);
  EXPECT_GE(a.capacity(), 100u);
  EXPECT_EQ(a.size(), 0u);
}

TEST(DynamicArray, RangeForIteration) {
  DynamicArray<int> a{1, 2, 3};
  int sum = 0;
  for (int v : a) sum += v;
  EXPECT_EQ(sum, 6);
}

TEST(DynamicArray, Clear) {
  DynamicArray<int> a{1, 2, 3};
  a.clear();
  EXPECT_TRUE(a.empty());
  EXPECT_EQ(a.size(), 0u);
}

TEST(DynamicArray, EmplaceBackConstructsInPlace) {
  DynamicArray<std::string> a;
  std::string& ref = a.emplace_back(3, 'z');
  EXPECT_EQ(ref, "zzz");
  EXPECT_EQ(a[0], "zzz");
}

}  // namespace
