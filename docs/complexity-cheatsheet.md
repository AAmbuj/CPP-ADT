# Complexity cheat sheet

Quick reference for interviews. Assume `n` elements unless noted.

## Data structures

| Structure                | Access | Search | Insert | Delete | Space | Notes |
|--------------------------|--------|--------|--------|--------|-------|-------|
| Dynamic array (`vector`) | O(1)   | O(n)   | O(1)*  | O(n)   | O(n)  | *amortized at end; O(n) in middle |
| Singly linked list       | O(n)   | O(n)   | O(1)   | O(1)†  | O(n)  | †given the node/prev; O(n) to find |
| Stack / Queue            | —      | —      | O(1)   | O(1)   | O(n)  | LIFO / FIFO ends only |
| Hash table               | —      | O(1)*  | O(1)*  | O(1)*  | O(n)  | *average; O(n) worst on collisions |
| Balanced BST (`map`)     | O(log n)| O(log n)| O(log n)| O(log n)| O(n) | ordered; in-order = sorted |
| Binary heap              | —      | O(n)   | O(log n)| O(log n)| O(n) | O(1) find-min/max; build O(n) |
| Trie                     | —      | O(L)   | O(L)   | O(L)   | O(Σ·N)| L = key length |
| Union-Find (DSU)         | —      | α(n)   | α(n)   | —      | O(n)  | ~O(1) with compression+rank |

## Sorting

| Algorithm      | Best      | Average    | Worst      | Space   | Stable |
|----------------|-----------|------------|------------|---------|--------|
| Insertion      | O(n)      | O(n²)      | O(n²)      | O(1)    | Yes    |
| Merge          | O(n log n)| O(n log n) | O(n log n) | O(n)    | Yes    |
| Quick (random) | O(n log n)| O(n log n) | O(n²)      | O(log n)| No     |
| Heap           | O(n log n)| O(n log n) | O(n log n) | O(1)    | No     |
| Counting/Radix | O(n + k)  | O(n + k)   | O(n + k)   | O(n + k)| Yes    |

Comparison sorts have a lower bound of `Ω(n log n)`.

## Graph algorithms (V vertices, E edges)

| Problem                 | Algorithm         | Time              |
|-------------------------|-------------------|-------------------|
| Traversal               | BFS / DFS         | O(V + E)          |
| Shortest path (unweighted) | BFS            | O(V + E)          |
| Shortest path (non-neg) | Dijkstra (heap)   | O((V + E) log V)  |
| Shortest path (neg ok)  | Bellman-Ford      | O(V·E)            |
| All-pairs shortest path | Floyd-Warshall    | O(V³)             |
| Minimum spanning tree   | Kruskal / Prim    | O(E log V)        |
| Topological sort        | Kahn / DFS        | O(V + E)          |

## The "Big-O of growth" ladder
`O(1) < O(log n) < O(n) < O(n log n) < O(n²) < O(2ⁿ) < O(n!)`

## Rules of thumb
- ~10⁸ simple operations per second is a rough budget for a 1s limit.
- `n ≤ 20` → exponential/backtracking may pass; `n ≤ 2000` → O(n²) ok;
  `n ≤ 10⁶` → need O(n) or O(n log n).
