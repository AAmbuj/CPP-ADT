#ifndef CPP_ADT_MODERN_CONSTEXPR_TMP_HPP
#define CPP_ADT_MODERN_CONSTEXPR_TMP_HPP

#include <cstddef>
#include <type_traits>

// constexpr functions, user-defined literals, and template metaprogramming.
//
// constexpr: evaluated at compile time when called with constant arguments,
//   at run time otherwise.  C++17 allows constexpr lambdas and `if constexpr`.
// TMP (Template MetaProgramming): perform computation on types and compile-time
//   constants using template specialisation rather than runtime code.
namespace cppadt::modern {

// ── constexpr functions ───────────────────────────────────────────────────────

// Fibonacci — the loop body is legal in constexpr since C++14.
constexpr long long fib(int n) {
  long long a = 0, b = 1;
  for (int i = 2; i <= n; ++i) {
    long long c = a + b;
    a = b;
    b = c;
  }
  return n <= 1 ? n : b;
}

// Fast integer power — O(log n) compile-time or run-time.
constexpr long long ipow(long long base, int exp) {
  long long result = 1;
  while (exp > 0) {
    if (exp & 1) result *= base;
    base *= base;
    exp >>= 1;
  }
  return result;
}

// Compile-time string length (null-terminated).
constexpr std::size_t cstrlen(const char* s) {
  std::size_t n = 0;
  while (*s++) ++n;
  return n;
}

// ── User-defined literals ─────────────────────────────────────────────────────
// Typed size units evaluated at compile time.
constexpr std::size_t operator""_B (unsigned long long n) { return n; }
constexpr std::size_t operator""_KB(unsigned long long n) { return n * 1024; }
constexpr std::size_t operator""_MB(unsigned long long n) { return n * 1024 * 1024; }

// ── Template metaprogramming ──────────────────────────────────────────────────

// Compile-time Fibonacci via std::integral_constant specialisation.
template <int N>
struct FibTMP : std::integral_constant<long long,
                                        FibTMP<N - 1>::value + FibTMP<N - 2>::value> {};
template <>
struct FibTMP<0> : std::integral_constant<long long, 0> {};
template <>
struct FibTMP<1> : std::integral_constant<long long, 1> {};

// Compile-time integer power.
template <long long Base, int Exp>
struct IPowTMP : std::integral_constant<long long,
                                         Base * IPowTMP<Base, Exp - 1>::value> {};
template <long long Base>
struct IPowTMP<Base, 0> : std::integral_constant<long long, 1> {};

// ── if constexpr: compile-time branching with no dead-code overhead ───────────
template <typename T>
constexpr auto abs_value(T x) {
  if constexpr (std::is_unsigned_v<T>) {
    return x;  // unsigned — negation is meaningless
  } else {
    return x < T{} ? -x : x;
  }
}

// Verify all key properties at compile time (inside the namespace so UDLs resolve).
static_assert(fib(10) == 55);
static_assert(ipow(2, 10) == 1024);
static_assert(cstrlen("hello") == 5);
static_assert(4_KB == 4096);
static_assert(1_MB == 1048576);
static_assert(FibTMP<10>::value == 55);
static_assert(IPowTMP<2, 10>::value == 1024);

}  // namespace cppadt::modern

#endif  // CPP_ADT_MODERN_CONSTEXPR_TMP_HPP
