#include "graph_algorithms.hpp"

#include <algorithm>
#include <limits>

#include <gtest/gtest.h>

namespace {

namespace ga = cppadt::graph_algorithms;
constexpr int INF = std::numeric_limits<int>::max() / 2;

// ── Bellman-Ford ──────────────────────────────────────────────────────────────
TEST(BellmanFord, BasicSSSP) {
  // DAG — no cycles, so no negative-cycle concern.
  std::vector<ga::BFEdge> edges{{0,1,1},{0,2,4},{1,2,-3},{1,3,2},{2,3,1}};
  auto d = ga::bellman_ford(4, edges, 0);
  ASSERT_TRUE(d.has_value());
  EXPECT_EQ((*d)[0], 0);
  EXPECT_EQ((*d)[1], 1);
  EXPECT_EQ((*d)[2], -2);  // 0→1→2: 1+(−3)=−2
  EXPECT_EQ((*d)[3], -1);  // 0→1→2→3: −2+1=−1
}
TEST(BellmanFord, NegativeCycleDetected) {
  std::vector<ga::BFEdge> edges{{0,1,1},{1,2,-3},{2,0,1}};
  EXPECT_FALSE(ga::bellman_ford(3, edges, 0).has_value());
}

// ── Floyd-Warshall ────────────────────────────────────────────────────────────
TEST(FloydWarshall, AllPairs) {
  // 0→1 w1, 1→2 w2, 0→2 w10
  std::vector<ga::BFEdge> edges{{0,1,1},{1,2,2},{0,2,10}};
  auto d = ga::floyd_warshall(3, edges);
  EXPECT_EQ(d[0][0], 0);
  EXPECT_EQ(d[0][1], 1);
  EXPECT_EQ(d[0][2], 3);  // 0→1→2 beats 0→2 direct
  EXPECT_EQ(d[1][0], INF);  // no path back
}

// ── Kruskal ───────────────────────────────────────────────────────────────────
TEST(Kruskal, BasicMST) {
  std::vector<ga::KruskalEdge> edges{
      {0,1,10},{0,2,6},{0,3,5},{1,3,15},{2,3,4}};
  auto r = ga::kruskal(4, edges);
  EXPECT_EQ(r.total_weight, 19);
  EXPECT_EQ(r.edges.size(), 3u);
}
TEST(Kruskal, DisconnectedThrows) {
  std::vector<ga::KruskalEdge> edges{{0,1,1}};
  EXPECT_THROW(ga::kruskal(4, edges), std::runtime_error);
}

// ── Kosaraju SCC ──────────────────────────────────────────────────────────────
TEST(Kosaraju, ThreeSCCs) {
  // 0→1→2→0 forms one SCC (size 3); 3→4→3 forms another (size 2).
  std::vector<std::vector<std::size_t>> adj(5);
  adj[0] = {1}; adj[1] = {2,3}; adj[2] = {0};
  adj[3] = {4}; adj[4] = {3};
  auto sccs = ga::kosaraju(5, adj);
  EXPECT_EQ(sccs.size(), 2u);
  std::vector<std::size_t> sizes;
  for (const auto& s : sccs) sizes.push_back(s.size());
  std::sort(sizes.begin(), sizes.end());
  EXPECT_EQ(sizes, (std::vector<std::size_t>{2, 3}));
}
TEST(Kosaraju, AllSingletons) {
  // DAG: no back edges, every vertex is its own SCC.
  std::vector<std::vector<std::size_t>> adj(3);
  adj[0] = {1}; adj[1] = {2};
  auto sccs = ga::kosaraju(3, adj);
  EXPECT_EQ(sccs.size(), 3u);
}

}  // namespace
