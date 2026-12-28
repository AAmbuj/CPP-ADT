#ifndef CPP_ADT_ALGORITHMS_GRAPH_ALGORITHMS_HPP
#define CPP_ADT_ALGORITHMS_GRAPH_ALGORITHMS_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <stack>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cppadt::graph_algorithms {

// ── Bellman-Ford ─────────────────────────────────────────────────────────────

struct BFEdge { std::size_t u, v; int w; };

// SSSP with negative weights. Returns nullopt for any vertex reachable via a
// negative cycle. O(V * E).
inline std::optional<std::vector<int>>
bellman_ford(std::size_t V, const std::vector<BFEdge>& edges, std::size_t src) {
  constexpr int INF = std::numeric_limits<int>::max() / 2;
  std::vector<int> dist(V, INF);
  dist[src] = 0;
  for (std::size_t i = 0; i + 1 < V; ++i) {
    for (const auto& e : edges) {
      if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) {
        dist[e.v] = dist[e.u] + e.w;
      }
    }
  }
  // V-th relaxation round: if anything improves, there's a negative cycle.
  for (const auto& e : edges) {
    if (dist[e.u] != INF && dist[e.u] + e.w < dist[e.v]) return std::nullopt;
  }
  return dist;
}

// ── Floyd-Warshall ────────────────────────────────────────────────────────────

// All-pairs shortest paths. dist[i][j] == INF means no path. O(V^3).
inline std::vector<std::vector<int>>
floyd_warshall(std::size_t V, const std::vector<BFEdge>& edges) {
  constexpr int INF = std::numeric_limits<int>::max() / 2;
  std::vector<std::vector<int>> d(V, std::vector<int>(V, INF));
  for (std::size_t i = 0; i < V; ++i) d[i][i] = 0;
  for (const auto& e : edges) d[e.u][e.v] = std::min(d[e.u][e.v], e.w);
  for (std::size_t k = 0; k < V; ++k)
    for (std::size_t i = 0; i < V; ++i)
      for (std::size_t j = 0; j < V; ++j)
        if (d[i][k] != INF && d[k][j] != INF)
          d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
  return d;
}

// ── Kruskal's MST ────────────────────────────────────────────────────────────

struct KruskalEdge { std::size_t u, v; int w; };

// Minimum spanning tree via Kruskal + DSU. Returns the MST edges and total weight.
// Throws if the graph is not connected (for the V-vertex component).
struct MSTResult { std::vector<KruskalEdge> edges; int total_weight; };

inline MSTResult kruskal(std::size_t V, std::vector<KruskalEdge> edges) {
  std::sort(edges.begin(), edges.end(),
            [](const KruskalEdge& a, const KruskalEdge& b) { return a.w < b.w; });
  std::vector<std::size_t> parent(V), rank(V, 0);
  std::iota(parent.begin(), parent.end(), std::size_t{0});

  std::function<std::size_t(std::size_t)> find = [&](std::size_t x) -> std::size_t {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
  };
  MSTResult result;
  for (const KruskalEdge& e : edges) {
    std::size_t pu = find(e.u), pv = find(e.v);
    if (pu == pv) continue;
    if (rank[pu] < rank[pv]) std::swap(pu, pv);
    parent[pv] = pu;
    if (rank[pu] == rank[pv]) ++rank[pu];
    result.edges.push_back(e);
    result.total_weight += e.w;
    if (result.edges.size() == V - 1) break;
  }
  if (result.edges.size() != V - 1)
    throw std::runtime_error("kruskal: graph is not connected");
  return result;
}

// ── Kosaraju's SCC ────────────────────────────────────────────────────────────

// Strongly connected components via two DFS passes. Returns a vector of SCCs,
// each SCC is a list of vertices. O(V + E).
inline std::vector<std::vector<std::size_t>>
kosaraju(std::size_t V, const std::vector<std::vector<std::size_t>>& adj) {
  // Pass 1: finish-time order on original graph.
  std::vector<bool> visited(V, false);
  std::stack<std::size_t> order;
  std::function<void(std::size_t)> dfs1 = [&](std::size_t u) {
    visited[u] = true;
    for (std::size_t w : adj[u]) if (!visited[w]) dfs1(w);
    order.push(u);
  };
  for (std::size_t i = 0; i < V; ++i) if (!visited[i]) dfs1(i);

  // Build transposed graph.
  std::vector<std::vector<std::size_t>> radj(V);
  for (std::size_t u = 0; u < V; ++u)
    for (std::size_t w : adj[u]) radj[w].push_back(u);

  // Pass 2: DFS on transposed graph in reverse finish order.
  std::fill(visited.begin(), visited.end(), false);
  std::vector<std::vector<std::size_t>> sccs;
  std::function<void(std::size_t, std::vector<std::size_t>&)> dfs2 =
      [&](std::size_t u, std::vector<std::size_t>& scc) {
        visited[u] = true;
        scc.push_back(u);
        for (std::size_t w : radj[u]) if (!visited[w]) dfs2(w, scc);
      };
  while (!order.empty()) {
    std::size_t u = order.top(); order.pop();
    if (!visited[u]) {
      sccs.emplace_back();
      dfs2(u, sccs.back());
    }
  }
  return sccs;
}

}  // namespace cppadt::graph_algorithms

#endif  // CPP_ADT_ALGORITHMS_GRAPH_ALGORITHMS_HPP
