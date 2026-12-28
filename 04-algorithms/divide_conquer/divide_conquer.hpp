#ifndef CPP_ADT_ALGORITHMS_DIVIDE_CONQUER_HPP
#define CPP_ADT_ALGORITHMS_DIVIDE_CONQUER_HPP

#include <algorithm>
#include <climits>
#include <cmath>
#include <random>
#include <utility>
#include <vector>

// Divide and conquer: split the problem, solve each half recursively, combine.
// Every D&C algorithm implies a recurrence T(n):
//   Quick select: T(n) = T(n/2) + O(n) → O(n) average    (Case 3)
//   Merge sort:   T(n) = 2T(n/2) + O(n) → O(n log n)     (Case 2)
//   Closest pair: T(n) = 2T(n/2) + O(n log n) → O(n log²n)
namespace cppadt::algorithms {

// ── Quick select: kth smallest element (1-based) — O(n) average ──────────────
inline int quick_select(std::vector<int> nums, int k) {
  std::mt19937 rng{42};  // fixed seed for deterministic tests
  int lo = 0, hi = static_cast<int>(nums.size()) - 1;
  --k;  // convert to 0-based target index
  while (lo < hi) {
    std::uniform_int_distribution<int> dist(lo, hi);
    std::swap(nums[dist(rng)], nums[hi]);
    int pivot = nums[hi], store = lo;
    for (int j = lo; j < hi; ++j)
      if (nums[j] <= pivot) std::swap(nums[store++], nums[j]);
    std::swap(nums[store], nums[hi]);
    if (store == k) break;
    if (store < k) lo = store + 1;
    else hi = store - 1;
  }
  return nums[k];
}

// ── Count inversions — O(n log n) via merge sort ──────────────────────────────
// An inversion is a pair (i,j) with i<j but a[i]>a[j].
// Exchange argument: each merge step counts exactly the inversions crossing the
// midpoint; total = sum of these counts over all levels of the recursion tree.
namespace detail {
inline long long merge_count(std::vector<int>& a, int lo, int hi) {
  if (hi - lo <= 1) return 0;
  int mid = lo + (hi - lo) / 2;
  long long inv = merge_count(a, lo, mid) + merge_count(a, mid, hi);
  std::vector<int> tmp;
  int i = lo, j = mid;
  while (i < mid && j < hi) {
    if (a[i] <= a[j]) {
      tmp.push_back(a[i++]);
    } else {
      inv += mid - i;  // all a[i..mid-1] are greater than a[j]
      tmp.push_back(a[j++]);
    }
  }
  while (i < mid) tmp.push_back(a[i++]);
  while (j < hi) tmp.push_back(a[j++]);
  for (int t = lo; t < hi; ++t) a[t] = tmp[t - lo];
  return inv;
}
}  // namespace detail

inline long long count_inversions(std::vector<int> nums) {
  return detail::merge_count(nums, 0, static_cast<int>(nums.size()));
}

// ── Maximum subarray (D&C) — O(n log n) ──────────────────────────────────────
// Less efficient than Kadane's O(n), but demonstrates the D&C structure.
// Each level solves three sub-problems: left, right, and crossing.
namespace detail {
inline int max_crossing(const std::vector<int>& a, int lo, int mid, int hi) {
  int left_sum = INT_MIN / 2, sum = 0;
  for (int i = mid - 1; i >= lo; --i) {
    sum += a[i];
    left_sum = std::max(left_sum, sum);
  }
  int right_sum = INT_MIN / 2; sum = 0;
  for (int i = mid; i < hi; ++i) {
    sum += a[i];
    right_sum = std::max(right_sum, sum);
  }
  return left_sum + right_sum;
}
inline int max_sub_impl(const std::vector<int>& a, int lo, int hi) {
  if (hi - lo == 1) return a[lo];
  int mid = lo + (hi - lo) / 2;
  return std::max({max_sub_impl(a, lo, mid),
                   max_sub_impl(a, mid, hi),
                   max_crossing(a, lo, mid, hi)});
}
}  // namespace detail

inline int max_subarray_dc(const std::vector<int>& nums) {
  if (nums.empty()) return 0;
  return detail::max_sub_impl(nums, 0, static_cast<int>(nums.size()));
}

// ── Majority element — Boyer-Moore voting — O(n) time, O(1) space ─────────────
// Not classic D&C, but often taught together: the voting step is the same
// "discard pairs" idea as the D&C merge step for this problem.
inline int majority_element(const std::vector<int>& nums) {
  int candidate = nums[0], count = 0;
  for (int x : nums) {
    if (count == 0) candidate = x;
    count += (x == candidate) ? 1 : -1;
  }
  return candidate;
}

// ── Pow(x, n) iterative — demonstrates D&C recurrence T(n)=T(n/2)+O(1) → O(log n)
inline double pow_dc(double x, int n) {
  long long exp = n;
  if (exp < 0) { x = 1.0 / x; exp = -exp; }
  double result = 1.0;
  while (exp > 0) {
    if (exp & 1) result *= x;
    x *= x;
    exp >>= 1;
  }
  return result;
}

}  // namespace cppadt::algorithms
#endif  // CPP_ADT_ALGORITHMS_DIVIDE_CONQUER_HPP
