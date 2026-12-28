#ifndef CPP_ADT_ALGORITHMS_BIT_MATH_HPP
#define CPP_ADT_ALGORITHMS_BIT_MATH_HPP

#include <cstddef>
#include <cstdint>
#include <vector>

namespace cppadt::bit_math {

// ── Bit tricks ───────────────────────────────────────────────────────────────

inline bool is_power_of_two(uint32_t n) { return n > 0 && (n & (n - 1)) == 0; }
inline uint32_t count_bits(uint32_t n) {
  uint32_t c = 0;
  while (n) { n &= n - 1; ++c; }  // Brian Kernighan: clears the lowest set bit
  return c;
}
// Single number: XOR every element; duplicates cancel, leaving the unique one.
inline int single_number(const std::vector<int>& a) {
  int x = 0;
  for (int v : a) x ^= v;
  return x;
}
// Find two unique numbers when all others appear twice.
inline std::pair<int, int> two_single_numbers(const std::vector<int>& a) {
  int xor_all = 0;
  for (int v : a) xor_all ^= v;
  // Isolate any differing bit between the two unique numbers.
  int mask = xor_all & (-xor_all);
  int x = 0;
  for (int v : a) if (v & mask) x ^= v;
  return {x, xor_all ^ x};
}

// ── Number theory ─────────────────────────────────────────────────────────────

inline long long gcd(long long a, long long b) {
  while (b) { a %= b; std::swap(a, b); }
  return a;
}
inline long long lcm(long long a, long long b) { return a / gcd(a, b) * b; }

// Fast exponentiation: base^exp mod m. O(log exp).
inline long long pow_mod(long long base, long long exp, long long m) {
  long long result = 1;
  base %= m;
  while (exp > 0) {
    if (exp & 1) result = result * base % m;
    base = base * base % m;
    exp >>= 1;
  }
  return result;
}

// Sieve of Eratosthenes: all primes up to n inclusive. O(n log log n).
inline std::vector<int> sieve(int n) {
  std::vector<bool> is_prime(n + 1, true);
  is_prime[0] = is_prime[1] = false;
  for (int i = 2; (long long)i * i <= n; ++i) {
    if (is_prime[i]) {
      for (int j = i * i; j <= n; j += i) is_prime[j] = false;
    }
  }
  std::vector<int> primes;
  for (int i = 2; i <= n; ++i) if (is_prime[i]) primes.push_back(i);
  return primes;
}

}  // namespace cppadt::bit_math

#endif  // CPP_ADT_ALGORITHMS_BIT_MATH_HPP
