#ifndef CPP_ADT_FUNDAMENTALS_TEMPLATES_HPP
#define CPP_ADT_FUNDAMENTALS_TEMPLATES_HPP

#include <algorithm>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// Generic programming with C++ templates: type deduction, class templates,
// partial specialisation, if constexpr (compile-time branching), variadic
// templates, and fold expressions.
namespace cppadt::fundamentals {

// ── Function template ─────────────────────────────────────────────────────────
// Type is deduced at the call site; works for any T with operator<.
template <typename T>
const T& tmax(const T& a, const T& b) {
  return a < b ? b : a;
}

// ── if constexpr (C++17) ──────────────────────────────────────────────────────
// Single function body, but branches are compiled based on type traits.
template <typename T>
std::string type_category() {
  if constexpr (std::is_integral_v<T>) {
    return "integral";
  } else if constexpr (std::is_floating_point_v<T>) {
    return "floating-point";
  } else if constexpr (std::is_pointer_v<T>) {
    return "pointer";
  } else {
    return "other";
  }
}

// ── Variadic template + C++17 fold expression ────────────────────────────────
// Sum any number of arguments of potentially mixed arithmetic types.
template <typename... Args>
auto sum_all(Args&&... args) {
  return (... + std::forward<Args>(args));  // left fold over +
}

// Count arguments at compile time.
template <typename... Args>
constexpr std::size_t arg_count(Args&&...) {
  return sizeof...(Args);
}

// ── Class template: generic fixed-size pair ───────────────────────────────────
template <typename A, typename B>
struct Pair {
  A first;
  B second;
  Pair(A a, B b) : first(std::move(a)), second(std::move(b)) {}
  bool operator==(const Pair& o) const { return first == o.first && second == o.second; }
};

// Class template deduction guide (CTAD) — auto-deduces A and B.
template <typename A, typename B>
Pair(A, B) -> Pair<A, B>;

// ── Partial specialisation: Pair<T,T> gains a sum() method ───────────────────
template <typename T>
struct Pair<T, T> {
  T first, second;
  Pair(T a, T b) : first(std::move(a)), second(std::move(b)) {}
  bool operator==(const Pair& o) const { return first == o.first && second == o.second; }
  T sum() const { return first + second; }  // only available when both types are the same
};

// ── Type trait: detect begin/end (is it a container?) ────────────────────────
template <typename T, typename = void>
struct has_begin_end : std::false_type {};

template <typename T>
struct has_begin_end<T, std::void_t<decltype(std::begin(std::declval<T>())),
                                     decltype(std::end(std::declval<T>()))>>
    : std::true_type {};

template <typename T>
constexpr bool is_container_v = has_begin_end<T>::value;

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_TEMPLATES_HPP
