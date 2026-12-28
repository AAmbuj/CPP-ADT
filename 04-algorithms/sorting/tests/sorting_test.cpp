#include "sorting.hpp"

#include <algorithm>
#include <functional>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::sorting::insertion_sort;
using cppadt::sorting::merge_sort;
using cppadt::sorting::quick_sort;

std::vector<int> reference_sorted(std::vector<int> v) {
  std::sort(v.begin(), v.end());
  return v;
}

template <typename Sorter>
void check_against_std_sort(Sorter sort_fn) {
  const std::vector<std::vector<int>> inputs = {
      {}, {1}, {2, 1}, {1, 2, 3}, {3, 2, 1}, {5, 5, 5, 5}, {4, 1, 3, 2, 5, 0, -1, -9, 7},
  };
  for (auto in : inputs) {
    auto expected = reference_sorted(in);
    sort_fn(in);
    EXPECT_EQ(in, expected);
  }
  std::mt19937 gen(123);
  std::uniform_int_distribution<int> dist(-1000, 1000);
  std::vector<int> big(1000);
  for (int& x : big) x = dist(gen);
  auto expected = reference_sorted(big);
  sort_fn(big);
  EXPECT_EQ(big, expected);
}

TEST(Sorting, InsertionSort) {
  check_against_std_sort([](std::vector<int>& v) { insertion_sort(v); });
}

TEST(Sorting, MergeSort) {
  check_against_std_sort([](std::vector<int>& v) { merge_sort(v); });
}

TEST(Sorting, QuickSort) {
  check_against_std_sort([](std::vector<int>& v) { quick_sort(v); });
}

TEST(Sorting, DescendingComparator) {
  std::vector<int> v{1, 5, 2, 4, 3};
  merge_sort(v, std::greater<int>{});
  EXPECT_EQ(v, (std::vector<int>{5, 4, 3, 2, 1}));
}

TEST(Sorting, SortsStrings) {
  std::vector<std::string> v{"banana", "apple", "cherry"};
  quick_sort(v);
  EXPECT_EQ(v, (std::vector<std::string>{"apple", "banana", "cherry"}));
}

TEST(Sorting, MergeSortIsStable) {
  using P = std::pair<int, int>;  // (key, original index)
  std::vector<P> v{{1, 0}, {2, 1}, {1, 2}, {2, 3}, {1, 4}};
  merge_sort(v, [](const P& a, const P& b) { return a.first < b.first; });
  const std::vector<P> expected{{1, 0}, {1, 2}, {1, 4}, {2, 1}, {2, 3}};
  EXPECT_EQ(v, expected);
}

}  // namespace
