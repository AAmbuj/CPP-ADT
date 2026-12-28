#ifndef CPP_ADT_ALGORITHMS_SORTING_HPP
#define CPP_ADT_ALGORITHMS_SORTING_HPP

#include <cstddef>
#include <functional>
#include <random>
#include <utility>
#include <vector>

namespace cppadt::sorting {

// Stable, in-place O(n^2) sort; fast for small or nearly-sorted inputs.
template <typename T, typename Compare = std::less<T>>
void insertion_sort(std::vector<T>& a, Compare cmp = Compare{}) {
  for (std::size_t i = 1; i < a.size(); ++i) {
    T key = std::move(a[i]);
    std::size_t j = i;
    while (j > 0 && cmp(key, a[j - 1])) {
      a[j] = std::move(a[j - 1]);
      --j;
    }
    a[j] = std::move(key);
  }
}

namespace detail {

template <typename T, typename Compare>
void merge_sort_impl(std::vector<T>& a, std::vector<T>& buf, std::size_t lo,
                     std::size_t hi, Compare cmp) {
  if (hi - lo <= 1) return;
  std::size_t mid = lo + (hi - lo) / 2;
  merge_sort_impl(a, buf, lo, mid, cmp);
  merge_sort_impl(a, buf, mid, hi, cmp);
  std::size_t i = lo, j = mid, k = lo;
  while (i < mid && j < hi) {
    // Prefer the left run on ties to keep the sort stable.
    if (cmp(a[j], a[i])) {
      buf[k++] = std::move(a[j++]);
    } else {
      buf[k++] = std::move(a[i++]);
    }
  }
  while (i < mid) buf[k++] = std::move(a[i++]);
  while (j < hi) buf[k++] = std::move(a[j++]);
  for (std::size_t t = lo; t < hi; ++t) a[t] = std::move(buf[t]);
}

inline std::mt19937& rng() {
  static thread_local std::mt19937 gen{std::random_device{}()};
  return gen;
}

// Lomuto partition with a randomized pivot (avoids O(n^2) on sorted input).
template <typename T, typename Compare>
std::ptrdiff_t partition(std::vector<T>& a, std::ptrdiff_t lo, std::ptrdiff_t hi,
                         Compare cmp) {
  std::uniform_int_distribution<std::ptrdiff_t> dist(lo, hi);
  std::ptrdiff_t pivot_index = dist(rng());
  std::swap(a[static_cast<std::size_t>(pivot_index)], a[static_cast<std::size_t>(hi)]);
  const T& pivot = a[static_cast<std::size_t>(hi)];
  std::ptrdiff_t store = lo;
  for (std::ptrdiff_t j = lo; j < hi; ++j) {
    if (cmp(a[static_cast<std::size_t>(j)], pivot)) {
      std::swap(a[static_cast<std::size_t>(store)], a[static_cast<std::size_t>(j)]);
      ++store;
    }
  }
  std::swap(a[static_cast<std::size_t>(store)], a[static_cast<std::size_t>(hi)]);
  return store;
}

template <typename T, typename Compare>
void quick_sort_impl(std::vector<T>& a, std::ptrdiff_t lo, std::ptrdiff_t hi, Compare cmp) {
  while (lo < hi) {
    std::ptrdiff_t p = partition(a, lo, hi, cmp);
    // Recurse into the smaller side and loop on the larger: O(log n) stack depth.
    if (p - lo < hi - p) {
      quick_sort_impl(a, lo, p - 1, cmp);
      lo = p + 1;
    } else {
      quick_sort_impl(a, p + 1, hi, cmp);
      hi = p - 1;
    }
  }
}

}  // namespace detail

// Stable O(n log n) sort using O(n) auxiliary space.
template <typename T, typename Compare = std::less<T>>
void merge_sort(std::vector<T>& a, Compare cmp = Compare{}) {
  if (a.size() <= 1) return;
  std::vector<T> buf(a.size());
  detail::merge_sort_impl(a, buf, 0, a.size(), cmp);
}

// Average O(n log n), in-place, not stable. Randomized pivot for robustness.
template <typename T, typename Compare = std::less<T>>
void quick_sort(std::vector<T>& a, Compare cmp = Compare{}) {
  if (a.size() <= 1) return;
  detail::quick_sort_impl(a, 0, static_cast<std::ptrdiff_t>(a.size()) - 1, cmp);
}

}  // namespace cppadt::sorting

#endif  // CPP_ADT_ALGORITHMS_SORTING_HPP
