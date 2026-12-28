#include "FenwickTree.hpp"

#include <numeric>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::FenwickTree;

// Brute-force reference: sum of data[l-1 .. r-1] (1-based l,r).
int brute_range(const std::vector<int>& d, std::size_t l, std::size_t r) {
  int s = 0;
  for (std::size_t i = l - 1; i < r; ++i) s += d[i];
  return s;
}

TEST(FenwickTree, PrefixSums) {
  FenwickTree<int> bit({1, 2, 3, 4, 5});
  EXPECT_EQ(bit.prefix(1), 1);
  EXPECT_EQ(bit.prefix(3), 6);
  EXPECT_EQ(bit.prefix(5), 15);
}

TEST(FenwickTree, RangeQuery) {
  FenwickTree<int> bit({1, 2, 3, 4, 5});
  EXPECT_EQ(bit.query(2, 4), 9);
  EXPECT_EQ(bit.query(1, 5), 15);
  EXPECT_EQ(bit.query(3, 3), 3);
}

TEST(FenwickTree, PointAddAndQuery) {
  FenwickTree<int> bit({1, 2, 3, 4, 5});
  bit.add(3, 10);  // position 3 becomes 13
  EXPECT_EQ(bit.query(1, 3), 16);
  EXPECT_EQ(bit.query(3, 5), 22);
}

TEST(FenwickTree, SetPoint) {
  FenwickTree<int> bit({5, 5, 5, 5, 5});
  bit.set(2, 1);
  EXPECT_EQ(bit.prefix(2), 6);
  EXPECT_EQ(bit.prefix(5), 21);
}

TEST(FenwickTree, MatchesBruteForce) {
  const std::vector<int> data{3, 1, 4, 1, 5, 9, 2, 6};
  FenwickTree<int> bit(data);
  for (std::size_t l = 1; l <= data.size(); ++l) {
    for (std::size_t r = l; r <= data.size(); ++r) {
      EXPECT_EQ(bit.query(l, r), brute_range(data, l, r))
          << "range [" << l << "," << r << "]";
    }
  }
}

TEST(FenwickTree, LargeMonotonicInput) {
  const std::size_t n = 1024;
  FenwickTree<long long> bit(n);
  for (std::size_t i = 1; i <= n; ++i) bit.add(i, static_cast<long long>(i));
  EXPECT_EQ(bit.prefix(n), static_cast<long long>(n * (n + 1) / 2));
}

}  // namespace
