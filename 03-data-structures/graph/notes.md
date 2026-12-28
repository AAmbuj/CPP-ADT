# Graph (adjacency list)

Vertices are integers `[0, V)`. Edges are stored as vectors of `{to, weight}` structs —
one vector per source vertex. See [Graph.hpp](Graph.hpp). A constructor flag selects
directed (default) or undirected; undirected `add_edge` inserts both directions.

## Algorithms included
| Algorithm          | Complexity     | Solves                                     |
|--------------------|----------------|--------------------------------------------|
| BFS                | O(V + E)       | shortest path (unweighted), level-order    |
| DFS (iterative)    | O(V + E)       | reachability, connected components         |
| Kahn's topo sort   | O(V + E)       | task scheduling; detects cycles            |
| Dijkstra (lazy)    | O((V+E) log V) | SSSP with non-negative weights             |

## Representation trade-offs
| | Adjacency list | Adjacency matrix |
|---|---|---|
| Space | O(V + E) | O(V²) |
| `add_edge` | O(1) | O(1) |
| Check edge | O(degree) | O(1) |
| Iterate neighbours | O(degree) | O(V) |

Use a matrix for dense graphs or when O(1) edge lookup matters.

## Dijkstra notes
Uses a **lazy min-heap**: stale entries are left in the heap and discarded by the
`d > dist[u]` guard when they pop. For dense graphs (`E ≈ V²`) prefer a Fibonacci heap
(theory) or simply iterate instead of using a heap.

## Interview talking points
- BFS for unweighted shortest path; multi-source BFS (start with all sources in queue).
- DFS for cycle detection, SCC (Kosaraju/Tarjan), articulation points.
- Dijkstra for non-negative weights; Bellman-Ford for negative edges.
- Kruskal/Prim for MST; union-find is the backbone of Kruskal.
- Common patterns: topological sort + DP for shortest/longest path in a DAG.

## Self-check
- [ ] I can implement BFS and DFS iteratively.
- [ ] I can run Kahn's algorithm on a DAG and detect a cycle.
- [ ] I can implement Dijkstra with a priority queue.
- [ ] I know when to choose BFS vs Dijkstra vs Bellman-Ford.
