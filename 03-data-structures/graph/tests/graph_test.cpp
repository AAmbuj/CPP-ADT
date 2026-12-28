#include "Graph.hpp"

#include <algorithm>
#include <set>
#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::Graph;

// ── BFS ────────────────────────────────────────────────────────────────────
TEST(Graph, BfsVisitsAllReachableVertices) {
  Graph g(6);
  g.add_edge(0, 1); g.add_edge(0, 2);
  g.add_edge(1, 3); g.add_edge(2, 4);
  std::vector<std::size_t> visited;
  g.bfs(0, [&](std::size_t v, int) { visited.push_back(v); });
  std::sort(visited.begin(), visited.end());
  EXPECT_EQ(visited, (std::vector<std::size_t>{0, 1, 2, 3, 4}));
  EXPECT_EQ(visited.size(), 5u);  // vertex 5 is unreachable
}

TEST(Graph, BfsDistances) {
  Graph g(5);
  g.add_edge(0, 1); g.add_edge(0, 2);
  g.add_edge(1, 3); g.add_edge(2, 4);
  std::vector<int> dist(5, -1);
  g.bfs(0, [&](std::size_t v, int d) { dist[v] = d; });
  EXPECT_EQ(dist[0], 0);
  EXPECT_EQ(dist[1], 1);
  EXPECT_EQ(dist[2], 1);
  EXPECT_EQ(dist[3], 2);
  EXPECT_EQ(dist[4], 2);
}

// ── DFS ────────────────────────────────────────────────────────────────────
TEST(Graph, DfsVisitsAllReachableVertices) {
  Graph g(5);
  g.add_edge(0, 1); g.add_edge(0, 2);
  g.add_edge(1, 3); g.add_edge(2, 4);
  std::set<std::size_t> visited;
  g.dfs(0, [&](std::size_t v) { visited.insert(v); });
  EXPECT_EQ(visited.size(), 5u);
  EXPECT_EQ(visited.count(0), 1u);
  EXPECT_EQ(visited.count(4), 1u);
}

// ── Topological sort ───────────────────────────────────────────────────────
TEST(Graph, TopoSortDAG) {
  // 5 → 2 → 3, 5 → 0, 4 → 0, 4 → 1, 2 → 3
  Graph g(6);
  g.add_edge(5, 2); g.add_edge(5, 0);
  g.add_edge(4, 0); g.add_edge(4, 1);
  g.add_edge(2, 3); g.add_edge(3, 1);
  auto order = g.topo_sort();
  EXPECT_EQ(order.size(), 6u);
  // Every edge u→v must have u before v.
  std::vector<int> pos(6);
  for (int i = 0; i < 6; ++i) pos[order[i]] = i;
  EXPECT_LT(pos[5], pos[2]); EXPECT_LT(pos[5], pos[0]);
  EXPECT_LT(pos[4], pos[0]); EXPECT_LT(pos[4], pos[1]);
  EXPECT_LT(pos[2], pos[3]); EXPECT_LT(pos[3], pos[1]);
}

TEST(Graph, TopoSortThrowsOnCycle) {
  Graph g(3);
  g.add_edge(0, 1); g.add_edge(1, 2); g.add_edge(2, 0);
  EXPECT_THROW(g.topo_sort(), std::runtime_error);
}

// ── Dijkstra ───────────────────────────────────────────────────────────────
TEST(Graph, DijkstraShortestPaths) {
  // Graph from CLRS Dijkstra example (simplified)
  Graph g(5);
  g.add_edge(0, 1, 10); g.add_edge(0, 3, 5);
  g.add_edge(1, 2, 1);  g.add_edge(1, 3, 2);
  g.add_edge(2, 4, 4);
  g.add_edge(3, 1, 3);  g.add_edge(3, 2, 9); g.add_edge(3, 4, 2);
  g.add_edge(4, 0, 7);  g.add_edge(4, 2, 6);
  auto sp = g.dijkstra(0);
  EXPECT_EQ(sp.dist[0], 0);
  EXPECT_EQ(sp.dist[1], 8);  // 0→3→1
  EXPECT_EQ(sp.dist[2], 9);  // 0→3→1→2
  EXPECT_EQ(sp.dist[3], 5);  // 0→3
  EXPECT_EQ(sp.dist[4], 7);  // 0→3→4
}

TEST(Graph, DijkstraUnreachable) {
  Graph g(4);
  g.add_edge(0, 1); g.add_edge(1, 2);
  // vertex 3 is isolated
  auto sp = g.dijkstra(0);
  EXPECT_EQ(sp.dist[3], -1);
}

// ── Undirected graph ───────────────────────────────────────────────────────
TEST(Graph, UndirectedEdgesAreBidirectional) {
  Graph g(3, /*directed=*/false);
  g.add_edge(0, 1);
  EXPECT_EQ(g.neighbors(0).size(), 1u);
  EXPECT_EQ(g.neighbors(1).size(), 1u);  // reverse edge added automatically
}

}  // namespace
