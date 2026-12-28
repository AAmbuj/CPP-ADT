#ifndef CPP_ADT_DATA_STRUCTURES_GRAPH_HPP
#define CPP_ADT_DATA_STRUCTURES_GRAPH_HPP

#include <cstddef>
#include <functional>
#include <optional>
#include <queue>
#include <stack>
#include <stdexcept>
#include <vector>

namespace cppadt {

// Directed or undirected weighted graph stored as an adjacency list.
// Vertices are integers in [0, V). Edge weights default to 1 for unweighted graphs.
class Graph {
 public:
  struct Edge {
    std::size_t to;
    int weight;
  };

  explicit Graph(std::size_t vertices, bool directed = true)
      : adj_(vertices), directed_(directed) {}

  std::size_t vertices() const noexcept { return adj_.size(); }
  std::size_t edges() const noexcept { return edge_count_; }
  bool is_directed() const noexcept { return directed_; }

  const std::vector<Edge>& neighbors(std::size_t v) const { return adj_[v]; }

  void add_edge(std::size_t u, std::size_t v, int weight = 1) {
    adj_[u].push_back({v, weight});
    if (!directed_) adj_[v].push_back({u, weight});
    ++edge_count_;
  }

  // BFS from src. Visits each reachable vertex once; calls visitor(v, dist).
  void bfs(std::size_t src,
           const std::function<void(std::size_t, int)>& visitor) const {
    std::vector<bool> visited(adj_.size(), false);
    std::queue<std::pair<std::size_t, int>> q;
    visited[src] = true;
    q.push({src, 0});
    while (!q.empty()) {
      auto [u, dist] = q.front();
      q.pop();
      visitor(u, dist);
      for (const Edge& e : adj_[u]) {
        if (!visited[e.to]) {
          visited[e.to] = true;
          q.push({e.to, dist + 1});
        }
      }
    }
  }

  // DFS from src (iterative). Visits each reachable vertex once; calls visitor(v).
  void dfs(std::size_t src,
           const std::function<void(std::size_t)>& visitor) const {
    std::vector<bool> visited(adj_.size(), false);
    std::stack<std::size_t> s;
    s.push(src);
    while (!s.empty()) {
      std::size_t u = s.top();
      s.pop();
      if (visited[u]) continue;
      visited[u] = true;
      visitor(u);
      for (const Edge& e : adj_[u]) {
        if (!visited[e.to]) s.push(e.to);
      }
    }
  }

  // Kahn's algorithm: BFS-based topological sort. Returns the topological order.
  // Throws if the graph contains a cycle (i.e. is not a DAG).
  std::vector<std::size_t> topo_sort() const {
    if (!directed_) throw std::logic_error("topo_sort: requires a directed graph");
    const std::size_t V = adj_.size();
    std::vector<int> indegree(V, 0);
    for (std::size_t u = 0; u < V; ++u)
      for (const Edge& e : adj_[u]) ++indegree[e.to];

    std::queue<std::size_t> q;
    for (std::size_t v = 0; v < V; ++v)
      if (indegree[v] == 0) q.push(v);

    std::vector<std::size_t> order;
    order.reserve(V);
    while (!q.empty()) {
      std::size_t u = q.front();
      q.pop();
      order.push_back(u);
      for (const Edge& e : adj_[u]) {
        if (--indegree[e.to] == 0) q.push(e.to);
      }
    }
    if (order.size() != V)
      throw std::runtime_error("topo_sort: graph contains a cycle");
    return order;
  }

  // Dijkstra's shortest path from src. Returns {dist, parent} vectors;
  // dist[v] == -1 means unreachable. Only correct for non-negative weights.
  struct ShortestPaths {
    std::vector<int> dist;
    std::vector<std::optional<std::size_t>> parent;
  };
  ShortestPaths dijkstra(std::size_t src) const {
    const std::size_t V = adj_.size();
    constexpr int INF = -1;
    std::vector<int> dist(V, INF);
    std::vector<std::optional<std::size_t>> parent(V, std::nullopt);
    dist[src] = 0;
    // min-heap of (distance, vertex)
    using PV = std::pair<int, std::size_t>;
    std::priority_queue<PV, std::vector<PV>, std::greater<PV>> pq;
    pq.push({0, src});
    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d > dist[u]) continue;  // stale entry
      for (const Edge& e : adj_[u]) {
        int nd = dist[u] + e.weight;
        if (dist[e.to] == INF || nd < dist[e.to]) {
          dist[e.to] = nd;
          parent[e.to] = u;
          pq.push({nd, e.to});
        }
      }
    }
    return {std::move(dist), std::move(parent)};
  }

 private:
  std::vector<std::vector<Edge>> adj_;
  bool directed_;
  std::size_t edge_count_ = 0;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_GRAPH_HPP
