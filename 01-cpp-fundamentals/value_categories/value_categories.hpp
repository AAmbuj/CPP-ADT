#ifndef CPP_ADT_FUNDAMENTALS_VALUE_CATEGORIES_HPP
#define CPP_ADT_FUNDAMENTALS_VALUE_CATEGORIES_HPP

#include <string>
#include <type_traits>
#include <utility>

// Value categories in C++17:
//   lvalue  — has an address; bindable to lvalue-ref (T&).
//   prvalue — pure temporary; no persistent storage.
//   xvalue  — "expiring" lvalue; result of std::move(); bindable to rvalue-ref (T&&).
//   rvalue  = prvalue | xvalue (bindable to T&&, not to T&).
namespace cppadt::fundamentals {

// Overload set: resolve which reference category was passed.
inline std::string ref_kind(int&)        { return "lvalue-ref"; }
inline std::string ref_kind(const int&)  { return "const-lvalue-ref"; }
inline std::string ref_kind(int&&)       { return "rvalue-ref"; }

// Perfect forwarding: T is deduced as T& for lvalues, T for rvalues.
// std::forward<T> restores the original value category.
template <typename T>
std::string forward_kind(T&& x) {
  // T is an lvalue-ref type when caller passed an lvalue.
  return std::is_lvalue_reference_v<T> ? "lvalue" : "rvalue";
}

// Wrapper that forwards its argument to ref_kind, preserving value category.
template <typename T>
std::string forwarding_wrapper(T&& x) {
  return ref_kind(std::forward<T>(x));  // T& → lvalue-ref overload, T → rvalue-ref overload
}

// Type trait helpers exposed so tests can assert properties at compile time.
template <typename T>
constexpr bool is_lvalue_ref = std::is_lvalue_reference_v<T>;

template <typename T>
constexpr bool is_rvalue_ref = std::is_rvalue_reference_v<T>;

// Utility: constructs T by perfectly forwarding args into its constructor.
template <typename T, typename... Args>
T construct_forwarding(Args&&... args) {
  return T(std::forward<Args>(args)...);
}

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_VALUE_CATEGORIES_HPP
