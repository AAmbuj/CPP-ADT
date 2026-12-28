#ifndef CPP_ADT_FUNDAMENTALS_TYPE_DEDUCTION_HPP
#define CPP_ADT_FUNDAMENTALS_TYPE_DEDUCTION_HPP

#include <map>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

// Type deduction rules are one of the most misunderstood C++ topics in interviews.
//
// auto:           deduces the value type (strips reference and top-level cv-qualifiers,
//                 same rules as template type parameter T).
// auto&:          deduces a reference; const auto& extends a temporary's lifetime.
// decltype(expr): gives the type of expr INCLUDING ref/cv-qualifiers.
// decltype((x)):  double parens → always an lvalue reference to x.
// decltype(auto): deduces using decltype rules, not auto rules (preserves refs).
//
// Structured bindings (C++17): auto [a, b] = expr;
//   Decompose pairs, tuples, arrays, or aggregates into named sub-objects.
//   The binding names can be references: auto& [a, b] = pair;
namespace cppadt::fundamentals {

// ── auto deduction: strips ref + top-level const ─────────────────────────────
// Returns true if a copy was made (the deduced type is not a reference).
template <typename T>
constexpr bool deduces_to_value() {
  return !std::is_reference_v<T>;
}

// ── decltype vs auto: the return-type forwarding difference ──────────────────
// auto return: always returns by value (strips references).
// decltype(auto) return: preserves the reference-ness of the returned expression.
template <typename T>
auto auto_return(T& x) { return x; }           // T deduced as value

template <typename T>
decltype(auto) decltype_auto_return(T& x) { return x; }  // preserves T&

// ── Compile-time type identity checks ────────────────────────────────────────
// is_same_v<T, U> verifies our deduction expectations in tests.

// auto in range-for: deduces value (copy) by default.
// auto& in range-for: deduces reference — no copies, mutations visible.
inline int sum_by_value_copy(std::vector<int> v) {
  int s = 0;
  for (auto x : v) s += x;  // x is a copy
  return s;
}
inline void double_elements(std::vector<int>& v) {
  for (auto& x : v) x *= 2;  // x is a reference — modifies in place
}

// ── Structured bindings (C++17) ───────────────────────────────────────────────

// Bind to pair members.
inline std::pair<int, std::string> make_kv(int k, std::string v) {
  return {k, std::move(v)};
}

// Structured bindings on arrays.
inline int array_sum_3(const int (&arr)[3]) {
  const auto& [a, b, c] = arr;
  return a + b + c;
}

// Decompose a map entry (std::pair<const K, V>) in range-for.
inline int sum_map_values(const std::map<std::string, int>& m) {
  int s = 0;
  for (const auto& [key, val] : m) s += val;  // key unused → no warning with [[maybe_unused]] but ok here
  return s;
}

// Structured binding on a user-defined aggregate.
struct Point3D { int x, y, z; };
inline int point_sum(const Point3D& p) {
  const auto& [x, y, z] = p;
  return x + y + z;
}

// ── decltype rules ────────────────────────────────────────────────────────────

// decltype(x)  where x is a variable  → declared type of x.
// decltype((x)) where x is an lvalue  → T& (always a reference).
// decltype(f()) where f() is a call   → return type of f.
template <typename T>
using decay_t = std::decay_t<T>;

// Trailing return type: useful when the return type depends on parameters.
template <typename A, typename B>
auto add(A a, B b) -> decltype(a + b) { return a + b; }

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_TYPE_DEDUCTION_HPP
