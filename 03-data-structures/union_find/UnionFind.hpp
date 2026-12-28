#ifndef CPP_ADT_DATA_STRUCTURES_UNION_FIND_HPP
#define CPP_ADT_DATA_STRUCTURES_UNION_FIND_HPP

#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

namespace cppadt {

// Disjoint Set Union (union-find) over elements [0, n). Uses path halving on find and
// union by rank, giving near-constant amortized time (inverse Ackermann) per operation.
class UnionFind {
 public:
  explicit UnionFind(std::size_t n)
      : parent_(n), rank_(n, 0), size_(n, 1), component_count_(n) {
    std::iota(parent_.begin(), parent_.end(), std::size_t{0});
  }

  std::size_t find(std::size_t x) {
    while (parent_[x] != x) {
      parent_[x] = parent_[parent_[x]];  // path halving
      x = parent_[x];
    }
    return x;
  }

  // Merge the sets containing a and b. Returns false if they were already together.
  bool unite(std::size_t a, std::size_t b) {
    std::size_t ra = find(a);
    std::size_t rb = find(b);
    if (ra == rb) return false;
    if (rank_[ra] < rank_[rb]) std::swap(ra, rb);
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    if (rank_[ra] == rank_[rb]) ++rank_[ra];
    --component_count_;
    return true;
  }

  bool connected(std::size_t a, std::size_t b) { return find(a) == find(b); }
  std::size_t component_size(std::size_t x) { return size_[find(x)]; }
  std::size_t count() const noexcept { return component_count_; }

 private:
  std::vector<std::size_t> parent_;
  std::vector<std::size_t> rank_;
  std::vector<std::size_t> size_;
  std::size_t component_count_;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_UNION_FIND_HPP
