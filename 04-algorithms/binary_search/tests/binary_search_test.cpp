#include "binary_search.hpp"

#include <cmath>
#include <vector>

#include <gtest/gtest.h>

namespace {

namespace bs = cppadt::binary_search;

// ── find ─────────────────────────────────────────────────────────────────────
TEST(BinarySearch, FindPresent) {
  std::vector<int> a{1, 3, 5, 7, 9};
  EXPECT_EQ(*bs::find(a, 5), 2u);
  EXPECT_EQ(*bs::find(a, 1), 0u);
  EXPECT_EQ(*bs::find(a, 9), 4u);
}
TEST(BinarySearch, FindAbsent) {
  std::vector<int> a{1, 3, 5};
  EXPECT_FALSE(bs::find(a, 4).has_value());
  EXPECT_FALSE(bs::find(std::vector<int>{}, 1).has_value());
}

// ── lower_bound / upper_bound ─────────────────────────────────────────────────
TEST(BinarySearch, LowerBound) {
  std::vector<int> a{1, 2, 2, 3, 4};
  EXPECT_EQ(bs::lower_bound(a, 2), 1u);  // first 2
  EXPECT_EQ(bs::lower_bound(a, 0), 0u);
  EXPECT_EQ(bs::lower_bound(a, 5), 5u);  // past end
}
TEST(BinarySearch, UpperBound) {
  std::vector<int> a{1, 2, 2, 3, 4};
  EXPECT_EQ(bs::upper_bound(a, 2), 3u);  // one past last 2
  EXPECT_EQ(bs::upper_bound(a, 0), 0u);
  EXPECT_EQ(bs::upper_bound(a, 5), 5u);
}
TEST(BinarySearch, CountOccurrences) {
  std::vector<int> a{1, 2, 2, 2, 3};
  std::size_t count = bs::upper_bound(a, 2) - bs::lower_bound(a, 2);
  EXPECT_EQ(count, 3u);
}

// ── rotated array ─────────────────────────────────────────────────────────────
TEST(BinarySearch, FindRotated) {
  //  original: 1 2 3 4 5 6 7, rotated at index 3: 4 5 6 7 1 2 3
  std::vector<int> a{4, 5, 6, 7, 1, 2, 3};
  EXPECT_EQ(*bs::find_rotated(a, 5), 1u);
  EXPECT_EQ(*bs::find_rotated(a, 1), 4u);
  EXPECT_EQ(*bs::find_rotated(a, 3), 6u);
  EXPECT_FALSE(bs::find_rotated(a, 8).has_value());
  EXPECT_EQ(*bs::find_rotated(std::vector<int>{1}, 1), 0u);
}

// ── answer-space binary search ────────────────────────────────────────────────
TEST(BinarySearch, FirstTrue_SquareRoot) {
  // Find ceil(sqrt(n)) via binary search on the answer.
  for (long long n : {0LL, 1LL, 4LL, 8LL, 9LL, 100LL, 999983LL}) {
    long long result = bs::first_true(0, n, [n](long long x) { return x * x >= n; });
    long long expected = static_cast<long long>(std::ceil(std::sqrt(static_cast<double>(n))));
    EXPECT_EQ(result, expected) << "n=" << n;
  }
}
TEST(BinarySearch, FirstTrue_Allocation) {
  // Minimum capacity k such that ceil(n/k) pages <= m.
  auto check = [](long long k) {
    const long long n = 100, m = 10;
    long long pages = (n + k - 1) / k;
    return pages <= m;
  };
  EXPECT_EQ(bs::first_true(1, 100, check), 10LL);
}

}  // namespace
