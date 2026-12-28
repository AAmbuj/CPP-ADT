#ifndef CPP_ADT_PATTERNS_UNION_FIND_PATTERNS_HPP
#define CPP_ADT_PATTERNS_UNION_FIND_PATTERNS_HPP

#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

// Union-find (DSU) applied to graph and grid connectivity problems.
// A small DSU is defined inline so this header is self-contained.
namespace cppadt::patterns {

namespace detail {
struct DSU {
  std::vector<std::size_t> parent, rank, sz;
  std::size_t components;
  explicit DSU(std::size_t n) : parent(n), rank(n, 0), sz(n, 1), components(n) {
    std::iota(parent.begin(), parent.end(), std::size_t{0});
  }
  std::size_t find(std::size_t x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
  }
  bool unite(std::size_t a, std::size_t b) {
    a = find(a); b = find(b);
    if (a == b) return false;
    if (rank[a] < rank[b]) std::swap(a, b);
    parent[b] = a; sz[a] += sz[b];
    if (rank[a] == rank[b]) ++rank[a];
    --components;
    return true;
  }
  bool connected(std::size_t a, std::size_t b) { return find(a) == find(b); }
};
}  // namespace detail

// Count connected components in an undirected graph with n vertices. O(E · α(n)).
inline int count_components(int n, const std::vector<std::pair<int, int>>& edges) {
  detail::DSU dsu(n);
  for (const auto& [u, v] : edges) dsu.unite(u, v);
  return static_cast<int>(dsu.components);
}

// Return the edge that creates a cycle in an undirected graph (redundant connection).
// Vertices are 1-indexed (the classic LeetCode convention). Returns {-1,-1} if none.
inline std::pair<int, int> redundant_connection(
    int n, const std::vector<std::pair<int, int>>& edges) {
  detail::DSU dsu(n + 1);  // 1-indexed: allocate one extra slot
  for (const auto& [u, v] : edges) {
    if (!dsu.unite(u, v)) return {u, v};
  }
  return {-1, -1};
}

// Number of islands using DSU on the grid. O(rows * cols * α(rows*cols)).
inline int num_islands_dsu(std::vector<std::vector<char>> grid) {
  if (grid.empty()) return 0;
  int rows = static_cast<int>(grid.size());
  int cols = static_cast<int>(grid[0].size());
  detail::DSU dsu(rows * cols);
  int water = 0;  // cells that are '0'
  const int dr[] = {0, 1};
  const int dc[] = {1, 0};
  for (int r = 0; r < rows; ++r) {
    for (int c = 0; c < cols; ++c) {
      if (grid[r][c] == '0') { ++water; continue; }
      for (int d = 0; d < 2; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < rows && nc < cols && grid[nr][nc] == '1') {
          dsu.unite(r * cols + c, nr * cols + nc);
        }
      }
    }
  }
  return static_cast<int>(dsu.components) - water;
}

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_UNION_FIND_PATTERNS_HPP
