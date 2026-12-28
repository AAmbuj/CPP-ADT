#ifndef CPP_ADT_FUNDAMENTALS_STL_ALGORITHMS_HPP
#define CPP_ADT_FUNDAMENTALS_STL_ALGORITHMS_HPP

#include <algorithm>
#include <iterator>
#include <numeric>
#include <string>
#include <vector>

// STL algorithm deep dive: the standard library's algorithm suite runs on any
// pair of iterators of the right category. Understanding their complexity and
// which iterator category they require is essential for interviews.
//
// Complexity quick-ref:
//   nth_element:   O(n) average   (intro-select)
//   partial_sort:  O(n log k)     (heap k smallest, then sort)
//   sort:          O(n log n)
//   lower_bound:   O(log n) on random-access, O(n) on forward
//   inplace_merge: O(n log n)
//   rotate:        O(n)
//   next_permutation: O(n)
namespace cppadt::fundamentals {

// ── Partitioning ─────────────────────────────────────────────────────────────

// Returns the first k smallest elements (unsorted) in [0..k) and the rest in [k..n).
// Uses nth_element which runs in O(n) average — faster than sorting for large n.
template <typename T>
std::vector<T> k_smallest_unsorted(std::vector<T> v, std::size_t k) {
  if (k >= v.size()) return v;
  std::nth_element(v.begin(), v.begin() + k, v.end());
  return {v.begin(), v.begin() + k};
}

// Returns the k smallest elements in sorted order using partial_sort. O(n log k).
template <typename T>
std::vector<T> k_smallest_sorted(std::vector<T> v, std::size_t k) {
  k = std::min(k, v.size());
  std::partial_sort(v.begin(), v.begin() + k, v.end());
  return {v.begin(), v.begin() + k};
}

// Separate elements satisfying pred from those that don't; preserves relative order.
template <typename T, typename P>
std::pair<std::vector<T>, std::vector<T>> stable_partition_copy(
    const std::vector<T>& v, P pred) {
  std::vector<T> yes, no;
  for (const T& x : v) (pred(x) ? yes : no).push_back(x);
  return {yes, no};
}

// ── Permutations & rotations ─────────────────────────────────────────────────

// Generate all permutations in lexicographic order.
template <typename T>
std::vector<std::vector<T>> all_permutations(std::vector<T> v) {
  std::sort(v.begin(), v.end());  // start from the smallest permutation
  std::vector<std::vector<T>> result;
  do { result.push_back(v); } while (std::next_permutation(v.begin(), v.end()));
  return result;
}

// Rotate the first n elements left by k positions. O(n).
template <typename T>
std::vector<T> rotate_left(std::vector<T> v, std::size_t k) {
  if (v.empty()) return v;
  k %= v.size();
  std::rotate(v.begin(), v.begin() + k, v.end());
  return v;
}

// ── Reductions ────────────────────────────────────────────────────────────────

template <typename T>
T prefix_sum_at(const std::vector<T>& v, std::size_t idx) {
  // std::partial_sum writes prefix sums into a new range.
  std::vector<T> ps(v.size());
  std::partial_sum(v.begin(), v.end(), ps.begin());
  return ps[idx];
}

template <typename T>
T dot_product(const std::vector<T>& a, const std::vector<T>& b) {
  return std::inner_product(a.begin(), a.end(), b.begin(), T{});
}

// ── Sorted-range algorithms ──────────────────────────────────────────────────

// Count occurrences of value in a sorted vector using equal_range. O(log n).
template <typename T>
std::size_t count_sorted(const std::vector<T>& v, const T& value) {
  auto [lo, hi] = std::equal_range(v.begin(), v.end(), value);
  return static_cast<std::size_t>(std::distance(lo, hi));
}

// Merge two sorted vectors; result is also sorted. O(m + n).
template <typename T>
std::vector<T> merge_sorted(const std::vector<T>& a, const std::vector<T>& b) {
  std::vector<T> result;
  result.resize(a.size() + b.size());
  std::merge(a.begin(), a.end(), b.begin(), b.end(), result.begin());
  return result;
}

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_STL_ALGORITHMS_HPP
