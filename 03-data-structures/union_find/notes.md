# Union-Find / Disjoint Set Union (DSU)

Tracks a partition of `{0, 1, …, n-1}` into disjoint sets and answers "are these two in
the same set?" while supporting fast merges. See [UnionFind.hpp](UnionFind.hpp).

## Two optimizations (both applied here)
- **Union by rank**: attach the shorter tree under the taller one so trees stay shallow.
- **Path compression** (here: *path halving*): during `find`, point each node at its
  grandparent, flattening the tree over time.

Together these give an amortized cost of **O(α(n))** per operation, where α is the inverse
Ackermann function — effectively a small constant (< 5 for any real `n`).

## API
| Method             | Meaning                                  |
|--------------------|------------------------------------------|
| `find(x)`          | representative (root) of x's set         |
| `unite(a, b)`      | merge the two sets; false if already one |
| `connected(a, b)`  | same set?                                |
| `component_size(x)`| size of x's set                          |
| `count()`          | number of disjoint sets                  |

## Interview talking points
- **Kruskal's MST**: sort edges, `unite` endpoints if not already `connected`.
- Number of connected components / provinces; accounts-merge; redundant connection.
- Detect a cycle in an **undirected** graph while adding edges.
- Why the near-constant amortized bound holds (rank + compression).

## Self-check
- [ ] I can implement find with path compression and union by rank from memory.
- [ ] I can use DSU to run Kruskal's algorithm.
- [ ] I can count connected components with DSU.
- [ ] I can detect an undirected cycle using DSU.
