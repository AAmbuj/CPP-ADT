#ifndef CPP_ADT_COMPLEXITY_RECURSION_HPP
#define CPP_ADT_COMPLEXITY_RECURSION_HPP

#include <cstddef>
#include <functional>
#include <optional>
#include <stack>
#include <unordered_map>
#include <vector>

// Classic recursive algorithms and their iterative equivalents.
// For each algorithm the recursion tree establishes the recurrence T(n),
// which the Master Theorem (or substitution) then solves.
//
//   Binary search: T(n) = T(n/2) + O(1)   → O(log n)  [Case 2]
//   Power (fast):  T(n) = T(n/2) + O(1)   → O(log n)
//   Merge sort:    T(n) = 2T(n/2) + O(n)  → O(n log n)[Case 2]
//   Naive fib:     T(n) = T(n-1)+T(n-2)+O(1) → O(2^n)  (not divide-and-conquer)
namespace cppadt::complexity {

// ── Fibonacci ────────────────────────────────────────────────────────────────

// Naive recursion: O(2^n) time, O(n) stack space.
inline long long fib_naive(int n) {
  if (n <= 1) return n;
  return fib_naive(n - 1) + fib_naive(n - 2);
}

// Top-down memoization: O(n) time, O(n) space.
inline long long fib_memo(int n) {
  std::unordered_map<int, long long> cache;
  std::function<long long(int)> f = [&](int k) -> long long {
    if (k <= 1) return k;
    auto it = cache.find(k);
    if (it != cache.end()) return it->second;
    return cache[k] = f(k - 1) + f(k - 2);
  };
  return f(n);
}

// Bottom-up iteration: O(n) time, O(1) space.
inline long long fib_iter(int n) {
  if (n <= 1) return n;
  long long a = 0, b = 1;
  for (int i = 2; i <= n; ++i) {
    long long c = a + b;
    a = b;
    b = c;
  }
  return b;
}

// ── Fast exponentiation ───────────────────────────────────────────────────────
// T(n) = T(n/2) + O(1) → O(log n) by the Master Theorem Case 2.
inline long long power(long long base, int exp) {
  if (exp == 0) return 1;
  if (exp % 2 == 0) {
    long long half = power(base, exp / 2);
    return half * half;
  }
  return base * power(base, exp - 1);
}

// ── Binary search (recursive) ────────────────────────────────────────────────
// T(n) = T(n/2) + O(1) → O(log n).
inline std::optional<std::size_t> bin_search(const std::vector<int>& a, int val,
                                              std::size_t lo, std::size_t hi) {
  if (lo >= hi) return std::nullopt;
  std::size_t mid = lo + (hi - lo) / 2;
  if (a[mid] == val) return mid;
  if (a[mid] < val) return bin_search(a, val, mid + 1, hi);
  return bin_search(a, val, lo, mid);
}
inline std::optional<std::size_t> bin_search(const std::vector<int>& a, int val) {
  return bin_search(a, val, 0, a.size());
}

// ── Tower of Hanoi ────────────────────────────────────────────────────────────
// Minimum moves = 2^n - 1. T(n) = 2T(n-1) + 1 → T(n) = 2^n - 1.
// Records each move as (from, to) disk labels.
inline std::vector<std::pair<char, char>> hanoi(int n, char from = 'A',
                                                  char to = 'C', char via = 'B') {
  if (n == 0) return {};
  auto moves = hanoi(n - 1, from, via, to);
  moves.push_back({from, to});
  auto rest = hanoi(n - 1, via, to, from);
  moves.insert(moves.end(), rest.begin(), rest.end());
  return moves;
}

// ── Flatten nested arrays (DFS recursion on a tree structure) ─────────────────
// Recursively flattens a vector-of-vectors one level deep. O(n).
template <typename T>
std::vector<T> flatten(const std::vector<std::vector<T>>& nested) {
  std::vector<T> result;
  for (const auto& inner : nested)
    result.insert(result.end(), inner.begin(), inner.end());
  return result;
}

// ── Stair climbing ────────────────────────────────────────────────────────────
// Number of ways to climb n stairs taking 1 or 2 steps. Same recurrence as
// Fibonacci: ways(n) = ways(n-1) + ways(n-2). O(n) iterative.
inline long long stair_ways(int n) {
  if (n <= 1) return 1;
  long long a = 1, b = 1;
  for (int i = 2; i <= n; ++i) { long long c = a + b; a = b; b = c; }
  return b;
}

}  // namespace cppadt::complexity
#endif  // CPP_ADT_COMPLEXITY_RECURSION_HPP
