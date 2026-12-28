#ifndef CPP_ADT_MODERN_OPTIONAL_STRING_VIEW_HPP
#define CPP_ADT_MODERN_OPTIONAL_STRING_VIEW_HPP

#include <any>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

// std::optional<T>  — a nullable value without heap allocation or sentinel magic.
// std::string_view  — non-owning reference into a string; zero-copy string passing.
// std::any          — type-erased container for any CopyConstructible value.
namespace cppadt::modern {

// ── std::optional ────────────────────────────────────────────────────────────

// Safe map lookup: returns nullopt if the key is absent.
template <typename K, typename V>
std::optional<V> safe_get(const std::unordered_map<K, V>& m, const K& key) {
  auto it = m.find(key);
  return it != m.end() ? std::optional<V>{it->second} : std::nullopt;
}

// Parse a decimal integer from a string_view; returns nullopt on failure.
inline std::optional<int> parse_int(std::string_view sv) {
  if (sv.empty()) return std::nullopt;
  try {
    std::size_t pos = 0;
    int val = std::stoi(std::string(sv), &pos);
    if (pos != sv.size()) return std::nullopt;
    return val;
  } catch (...) {
    return std::nullopt;
  }
}

// Chain two optional-returning functions (monadic bind, C++23 and_then equivalent).
template <typename T, typename F>
auto optional_chain(std::optional<T> opt, F f) -> decltype(f(*opt)) {
  if (!opt) return std::nullopt;
  return f(*opt);
}

// ── std::string_view ─────────────────────────────────────────────────────────

// Count occurrences of 'needle' inside 'haystack' without copying. O(n).
inline int count_occurrences(std::string_view haystack, std::string_view needle) {
  if (needle.empty()) return 0;
  int count = 0;
  for (std::size_t pos = 0;;) {
    pos = haystack.find(needle, pos);
    if (pos == std::string_view::npos) break;
    ++count;
    pos += needle.size();
  }
  return count;
}

// Trim leading and trailing whitespace, returning a view into the original. O(n).
inline std::string_view trim(std::string_view sv) {
  while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t')) sv.remove_prefix(1);
  while (!sv.empty() && (sv.back()  == ' ' || sv.back()  == '\t')) sv.remove_suffix(1);
  return sv;
}

// ── std::any ─────────────────────────────────────────────────────────────────

// Wrap any CopyConstructible value; retrieve with any_cast<T>.
// Throws std::bad_any_cast if T does not match the stored type.
inline std::any make_any_value(int x) { return std::any{x}; }

}  // namespace cppadt::modern
#endif  // CPP_ADT_MODERN_OPTIONAL_STRING_VIEW_HPP
