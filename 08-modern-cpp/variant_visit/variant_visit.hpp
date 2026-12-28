#ifndef CPP_ADT_MODERN_VARIANT_VISIT_HPP
#define CPP_ADT_MODERN_VARIANT_VISIT_HPP

#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

// std::variant (C++17): a type-safe tagged union. At most one alternative is
// active at a time. std::visit dispatches to the right overload at runtime
// with no dynamic allocation or virtual call.
//
// The "overloaded" helper merges multiple lambdas into one visitor via
// variadic inheritance + `using Fs::operator()...` (C++17).
namespace cppadt::modern {

// ── Overloaded helper ─────────────────────────────────────────────────────────
// Creates a visitor from multiple lambdas. Each lambda handles one alternative.
template <typename... Fs>
struct overloaded : Fs... {
  using Fs::operator()...;  // expose all call operators
};
template <typename... Fs>
overloaded(Fs...) -> overloaded<Fs...>;  // CTAD deduction guide

// ── Simple expression type: int | double | string ────────────────────────────
using Value = std::variant<int, double, std::string>;

// Returns the held value as a double (visits all three alternatives).
inline double to_double(const Value& v) {
  return std::visit(
      overloaded{
          [](int i) { return static_cast<double>(i); },
          [](double d) { return d; },
          [](const std::string& s) { return static_cast<double>(s.size()); }},
      v);
}

// Type-safe string representation via visit.
inline std::string to_string_value(const Value& v) {
  return std::visit(
      overloaded{[](int i) { return std::to_string(i); },
                 [](double d) { return std::to_string(d); },
                 [](const std::string& s) { return s; }},
      v);
}

// ── std::get_if: non-throwing access ─────────────────────────────────────────
// Returns a pointer to the held value if it has that type, nullptr otherwise.
template <typename T>
const T* get_if_holds(const Value& v) {
  return std::get_if<T>(&v);
}

// ── Recursive variant: JSON-like value ────────────────────────────────────────
// Forward-declared; actual definition below using incomplete-type trick.
struct JsonNull {};
struct JsonArray;
using JsonValue =
    std::variant<JsonNull, bool, int, double, std::string, JsonArray>;

struct JsonArray {
  std::vector<JsonValue> items;
};
// (Full recursive variants need indirection; this simplified version works for tests.)

}  // namespace cppadt::modern
#endif  // CPP_ADT_MODERN_VARIANT_VISIT_HPP
