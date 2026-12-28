#ifndef CPP_ADT_ALGORITHMS_TWO_POINTER_HPP
#define CPP_ADT_ALGORITHMS_TWO_POINTER_HPP

#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Two canonical templates used across hundreds of interview problems:
//   1. Opposite-end pointers — converge inward on a sorted (or sortable) array.
//   2. Sliding window — expand/shrink a variable-length window over a sequence.
namespace cppadt::two_pointer {

// ── Two-pointer: opposite ends ───────────────────────────────────────────────

// Find all pairs in a SORTED array that sum to the target. O(n).
inline std::vector<std::pair<int, int>> two_sum_sorted(const std::vector<int>& a,
                                                        int target) {
  std::vector<std::pair<int, int>> result;
  std::size_t lo = 0, hi = a.size() - 1;
  while (lo < hi) {
    int s = a[lo] + a[hi];
    if (s == target) {
      result.push_back({a[lo], a[hi]});
      while (lo < hi && a[lo] == a[lo + 1]) ++lo;
      while (lo < hi && a[hi] == a[hi - 1]) --hi;
      ++lo; --hi;
    } else if (s < target) {
      ++lo;
    } else {
      --hi;
    }
  }
  return result;
}

// Reverse a vector in place using opposite-end swap. O(n).
template <typename T>
void reverse(std::vector<T>& a) {
  std::size_t lo = 0, hi = a.empty() ? 0 : a.size() - 1;
  while (lo < hi) {
    std::swap(a[lo++], a[hi--]);
  }
}

// ── Sliding window ───────────────────────────────────────────────────────────

// Maximum sum of any contiguous subarray of length k. O(n).
inline long long max_sum_subarray_k(const std::vector<int>& a, std::size_t k) {
  if (a.size() < k) return 0;
  long long window = 0;
  for (std::size_t i = 0; i < k; ++i) window += a[i];
  long long best = window;
  for (std::size_t i = k; i < a.size(); ++i) {
    window += a[i] - a[i - k];
    if (window > best) best = window;
  }
  return best;
}

// Length of the longest substring with at most k distinct characters. O(n).
inline std::size_t longest_k_distinct(const std::string& s, std::size_t k) {
  std::unordered_map<char, int> freq;
  std::size_t best = 0, lo = 0;
  for (std::size_t hi = 0; hi < s.size(); ++hi) {
    ++freq[s[hi]];
    while (freq.size() > k) {
      if (--freq[s[lo]] == 0) freq.erase(s[lo]);
      ++lo;
    }
    best = std::max(best, hi - lo + 1);
  }
  return best;
}

// Length of the longest substring without repeating characters. O(n).
inline std::size_t longest_unique_substring(const std::string& s) {
  std::unordered_map<char, std::size_t> last_seen;
  std::size_t best = 0, lo = 0;
  for (std::size_t hi = 0; hi < s.size(); ++hi) {
    auto it = last_seen.find(s[hi]);
    if (it != last_seen.end() && it->second >= lo) lo = it->second + 1;
    last_seen[s[hi]] = hi;
    best = std::max(best, hi - lo + 1);
  }
  return best;
}

// Minimum length contiguous subarray with sum >= target. Returns 0 if none. O(n).
inline std::size_t min_subarray_sum(const std::vector<int>& a, int target) {
  std::size_t best = a.size() + 1, lo = 0;
  long long window = 0;
  for (std::size_t hi = 0; hi < a.size(); ++hi) {
    window += a[hi];
    while (window >= target) {
      best = std::min(best, hi - lo + 1);
      window -= a[lo++];
    }
  }
  return best <= a.size() ? best : 0;
}

}  // namespace cppadt::two_pointer

#endif  // CPP_ADT_ALGORITHMS_TWO_POINTER_HPP
