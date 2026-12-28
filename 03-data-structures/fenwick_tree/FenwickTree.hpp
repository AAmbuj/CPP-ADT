#ifndef CPP_ADT_DATA_STRUCTURES_FENWICK_TREE_HPP
#define CPP_ADT_DATA_STRUCTURES_FENWICK_TREE_HPP

#include <cstddef>
#include <vector>

namespace cppadt {

// Binary Indexed Tree (Fenwick tree) for prefix-sum queries and point updates, both
// O(log n). The trick: index i is responsible for exactly lowbit(i) = i & (-i) elements,
// so update and query both touch O(log n) nodes by repeatedly adding or stripping lowbit.
// Indices are 1-based externally; internally the tree_ vector is 1-indexed (index 0 unused).
template <typename T>
class FenwickTree {
 public:
  explicit FenwickTree(std::size_t n) : tree_(n + 1, T{}) {}

  explicit FenwickTree(const std::vector<T>& data) : tree_(data.size() + 1, T{}) {
    for (std::size_t i = 0; i < data.size(); ++i) add(i + 1, data[i]);
  }

  std::size_t size() const noexcept { return tree_.size() - 1; }

  // Add delta to position i (1-based).
  void add(std::size_t i, T delta) {
    for (; i <= size(); i += i & (-i)) tree_[i] += delta;
  }

  // Set position i (1-based) to value by adding the difference.
  void set(std::size_t i, T value) { add(i, value - query(i, i)); }

  // Prefix sum [1, i] (1-based).
  T prefix(std::size_t i) const {
    T sum{};
    for (; i > 0; i -= i & (-i)) sum += tree_[i];
    return sum;
  }

  // Range sum [l, r] inclusive (1-based).
  T query(std::size_t l, std::size_t r) const {
    return prefix(r) - (l > 1 ? prefix(l - 1) : T{});
  }

 private:
  std::vector<T> tree_;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_FENWICK_TREE_HPP
