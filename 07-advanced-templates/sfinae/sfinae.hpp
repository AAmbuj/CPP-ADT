#ifndef CPP_ADT_ADVANCED_SFINAE_HPP
#define CPP_ADT_ADVANCED_SFINAE_HPP

#include <iterator>
#include <string>
#include <type_traits>
#include <utility>

// SFINAE — Substitution Failure Is Not An Error.
// Three tools that replaced raw SFINAE boilerplate in modern C++17:
//   1. enable_if_t     — hard-error unless condition holds.
//   2. void_t          — detect whether an expression is well-formed.
//   3. Detection idiom — generic is_detected<Op, T> trait.
//   4. Tag dispatch    — zero-cost compile-time algorithm selection via iterator tags.
namespace cppadt::advanced {

// ── 1. enable_if_t: constrain overloads to arithmetic types ──────────────────
template <typename T, std::enable_if_t<std::is_arithmetic_v<T>, int> = 0>
T safe_negate(T x) { return -x; }

// Two overloads that are selectively enabled by type trait:
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
std::string type_name(T) { return "integral"; }

template <typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
std::string type_name(T) { return "floating-point"; }

// ── 2. void_t: detect member functions ───────────────────────────────────────
template <typename T, typename = void>
struct has_size_method : std::false_type {};

template <typename T>
struct has_size_method<T, std::void_t<decltype(std::declval<T>().size())>>
    : std::true_type {};

template <typename T>
constexpr bool has_size_method_v = has_size_method<T>::value;

// Detect whether T supports operator+=(int)
template <typename T, typename = void>
struct supports_plus_assign : std::false_type {};

template <typename T>
struct supports_plus_assign<T, std::void_t<decltype(std::declval<T&>() += 1)>>
    : std::true_type {};

template <typename T>
constexpr bool supports_plus_assign_v = supports_plus_assign<T>::value;

// ── 3. Detection idiom: is_detected<Op, T> ───────────────────────────────────
// Op is an alias template that names some expression using T.
// detected_or<Default, Op, T> gives Op<T> if valid, Default otherwise.
template <typename Default, template <typename> class Op, typename T,
          typename = void>
struct detected_or_impl {
  using type = Default;
  static constexpr bool value = false;
};

template <typename Default, template <typename> class Op, typename T>
struct detected_or_impl<Default, Op, T, std::void_t<Op<T>>> {
  using type = Op<T>;
  static constexpr bool value = true;
};

template <template <typename> class Op, typename T>
constexpr bool is_detected_v =
    detected_or_impl<void, Op, T>::value;

// Example operation templates used with is_detected:
template <typename T>
using serialize_result_t = decltype(std::declval<T>().serialize());

// Use is_detected to call serialize() if available, else return a default.
template <typename T>
std::string try_serialize(const T& t) {
  if constexpr (is_detected_v<serialize_result_t, T>) {
    return t.serialize();
  } else {
    return "<not serializable>";
  }
}

// ── 4. Tag dispatch: algorithm selection via iterator category ───────────────
// Random-access iterators support O(1) advance; others need O(n) increment.
template <typename It>
std::ptrdiff_t counted_advance(It& it, std::ptrdiff_t n,
                                std::random_access_iterator_tag) {
  it += n;
  return 1;  // one constant-time step
}

template <typename It>
std::ptrdiff_t counted_advance(It& it, std::ptrdiff_t n,
                                std::input_iterator_tag) {
  for (std::ptrdiff_t i = 0; i < n; ++i) ++it;
  return n;  // n linear steps
}

template <typename It>
std::ptrdiff_t counted_advance(It& it, std::ptrdiff_t n) {
  return counted_advance(it, n,
                          typename std::iterator_traits<It>::iterator_category{});
}

}  // namespace cppadt::advanced
#endif  // CPP_ADT_ADVANCED_SFINAE_HPP
