#ifndef CPP_ADT_DATA_STRUCTURES_SEGMENT_TREE_HPP
#define CPP_ADT_DATA_STRUCTURES_SEGMENT_TREE_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace cppadt {

// Segment tree for associative range queries with point updates, both O(log n). The
// Combine operation and its identity are supplied at construction, so the same class
// handles sum, min, max, gcd, etc. Ranges passed to query() are inclusive [left, right].
template <typename T, typename Combine = std::plus<T>>
class SegmentTree {
 public:
  explicit SegmentTree(const std::vector<T>& data, T identity = T{},
                       Combine combine = Combine{})
      : n_(data.size()),
        identity_(std::move(identity)),
        combine_(std::move(combine)),
        tree_(4 * (data.size() == 0 ? 1 : data.size()), identity_) {
    if (n_ > 0) build(data, 1, 0, n_ - 1);
  }

  std::size_t size() const noexcept { return n_; }

  void update(std::size_t index, T value) {
    update_impl(1, 0, n_ - 1, index, std::move(value));
  }

  T query(std::size_t left, std::size_t right) const {
    if (n_ == 0) return identity_;
    return query_impl(1, 0, n_ - 1, left, right);
  }

 private:
  void build(const std::vector<T>& data, std::size_t node, std::size_t lo, std::size_t hi) {
    if (lo == hi) {
      tree_[node] = data[lo];
      return;
    }
    std::size_t mid = lo + (hi - lo) / 2;
    build(data, 2 * node, lo, mid);
    build(data, 2 * node + 1, mid + 1, hi);
    tree_[node] = combine_(tree_[2 * node], tree_[2 * node + 1]);
  }

  void update_impl(std::size_t node, std::size_t lo, std::size_t hi, std::size_t idx,
                   T value) {
    if (lo == hi) {
      tree_[node] = std::move(value);
      return;
    }
    std::size_t mid = lo + (hi - lo) / 2;
    if (idx <= mid) {
      update_impl(2 * node, lo, mid, idx, std::move(value));
    } else {
      update_impl(2 * node + 1, mid + 1, hi, idx, std::move(value));
    }
    tree_[node] = combine_(tree_[2 * node], tree_[2 * node + 1]);
  }

  T query_impl(std::size_t node, std::size_t lo, std::size_t hi, std::size_t l,
               std::size_t r) const {
    if (r < lo || hi < l) return identity_;          // disjoint
    if (l <= lo && hi <= r) return tree_[node];       // fully covered
    std::size_t mid = lo + (hi - lo) / 2;             // partial: split
    return combine_(query_impl(2 * node, lo, mid, l, r),
                    query_impl(2 * node + 1, mid + 1, hi, l, r));
  }

  std::size_t n_;
  T identity_;
  Combine combine_;
  std::vector<T> tree_;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_SEGMENT_TREE_HPP
