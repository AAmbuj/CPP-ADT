#ifndef CPP_ADT_ALGORITHMS_BINARY_SEARCH_HPP
#define CPP_ADT_ALGORITHMS_BINARY_SEARCH_HPP

#include <cstddef>
#include <functional>
#include <optional>
#include <vector>

// Every variant reduces to the same skeleton: maintain an invariant over [lo, hi] and
// narrow by half each step. Recognising which variant you need is the interview skill.
namespace cppadt::binary_search {

// ── Exact search ────────────────────────────────────────────────────────────

// Returns the index of value in the sorted vector, or std::nullopt.
template <typename T>
std::optional<std::size_t> find(const std::vector<T>& a, const T& value) {
  std::size_t lo = 0, hi = a.size();
  while (lo < hi) {
    std::size_t mid = lo + (hi - lo) / 2;
    if (a[mid] == value) return mid;
    if (a[mid] < value) lo = mid + 1;
    else hi = mid;
  }
  return std::nullopt;
}

// ── Boundary variants ───────────────────────────────────────────────────────

// First index where a[i] >= value (std::lower_bound equivalent).
template <typename T>
std::size_t lower_bound(const std::vector<T>& a, const T& value) {
  std::size_t lo = 0, hi = a.size();
  while (lo < hi) {
    std::size_t mid = lo + (hi - lo) / 2;
    if (a[mid] < value) lo = mid + 1;
    else hi = mid;
  }
  return lo;
}

// First index where a[i] > value (std::upper_bound equivalent).
template <typename T>
std::size_t upper_bound(const std::vector<T>& a, const T& value) {
  std::size_t lo = 0, hi = a.size();
  while (lo < hi) {
    std::size_t mid = lo + (hi - lo) / 2;
    if (a[mid] <= value) lo = mid + 1;
    else hi = mid;
  }
  return lo;
}

// ── Rotated sorted array ────────────────────────────────────────────────────

// Search in an array sorted then rotated at an unknown pivot. O(log n).
template <typename T>
std::optional<std::size_t> find_rotated(const std::vector<T>& a, const T& value) {
  if (a.empty()) return std::nullopt;
  std::size_t lo = 0, hi = a.size() - 1;
  while (lo <= hi) {
    std::size_t mid = lo + (hi - lo) / 2;
    if (a[mid] == value) return mid;
    // Left half is sorted.
    if (a[lo] <= a[mid]) {
      if (a[lo] <= value && value < a[mid]) hi = mid - 1;
      else lo = mid + 1;
    } else {  // right half is sorted
      if (a[mid] < value && value <= a[hi]) lo = mid + 1;
      else hi = mid - 1;
    }
  }
  return std::nullopt;
}

// ── Answer-space binary search ──────────────────────────────────────────────

// Find the minimum integer x in [lo, hi] such that predicate(x) is true.
// Assumes predicate is monotone: false…false…true…true.
inline long long first_true(long long lo, long long hi,
                             const std::function<bool(long long)>& pred) {
  while (lo < hi) {
    long long mid = lo + (hi - lo) / 2;
    if (pred(mid)) hi = mid;
    else lo = mid + 1;
  }
  return pred(lo) ? lo : hi + 1;  // hi+1 signals "none found"
}

}  // namespace cppadt::binary_search

#endif  // CPP_ADT_ALGORITHMS_BINARY_SEARCH_HPP
