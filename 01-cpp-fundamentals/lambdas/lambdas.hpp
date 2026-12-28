#ifndef CPP_ADT_FUNDAMENTALS_LAMBDAS_HPP
#define CPP_ADT_FUNDAMENTALS_LAMBDAS_HPP

#include <algorithm>
#include <functional>
#include <memory>
#include <numeric>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Lambdas, closures, std::function, and STL algorithm composition.
// Key ideas: capture modes ([=],[&],[x],[&x]), generic lambdas (auto params),
// std::function as a type-erased callable, and higher-order functions.
namespace cppadt::fundamentals {

// ── Higher-order utilities ────────────────────────────────────────────────────

// Apply f to every element and return the transformed vector.
template <typename T, typename F>
std::vector<T> map_vec(std::vector<T> v, F f) {
  for (auto& x : v) x = f(x);
  return v;
}

// Keep only elements for which pred returns true.
template <typename T, typename P>
std::vector<T> filter_vec(const std::vector<T>& v, P pred) {
  std::vector<T> r;
  for (const auto& x : v) if (pred(x)) r.push_back(x);
  return r;
}

// Left fold: init = f(f(f(init, v[0]), v[1]), ...)
template <typename T, typename F>
T fold_left(const std::vector<T>& v, T init, F f) {
  for (const auto& x : v) init = f(std::move(init), x);
  return init;
}

// Sort by a key extracted with key_fn, stable to preserve equal-key order.
template <typename T, typename K>
void sort_by(std::vector<T>& v, K key_fn) {
  std::stable_sort(v.begin(), v.end(),
                   [&](const T& a, const T& b) { return key_fn(a) < key_fn(b); });
}

// ── Memoize: cache previous results of a pure unary function ─────────────────
// Demonstrates: std::function, captures, shared state.
template <typename Key, typename Value>
std::function<Value(Key)> memoize(std::function<Value(Key)> f) {
  auto cache = std::make_shared<std::unordered_map<Key, Value>>();
  return [cache, f](Key k) -> Value {
    auto it = cache->find(k);
    if (it != cache->end()) return it->second;
    return (*cache)[k] = f(k);
  };
}

// ── Compose two functions: compose(f, g)(x) == f(g(x)) ───────────────────────
template <typename F, typename G>
auto compose(F f, G g) {
  return [f, g](auto x) { return f(g(x)); };
}

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_LAMBDAS_HPP
