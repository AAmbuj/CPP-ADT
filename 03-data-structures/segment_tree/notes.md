# Segment Tree

A **segment tree** answers **range queries** (sum, min, max, gcd, …) and applies **point
updates**, each in `O(log n)`. Every node covers a contiguous range; a leaf covers one
element and an internal node combines its two children. See [SegmentTree.hpp](SegmentTree.hpp).

This implementation is generic: you pass a `Combine` operation and its **identity** at
construction, so the same code does sum (`std::plus`, identity 0), max (identity `-∞`),
min, gcd, and so on. Ranges are inclusive `[left, right]`.

## How a query works
Recurse from the root over node ranges:
- **disjoint** with the query → return the identity;
- **fully inside** the query → return the node's stored value;
- **partial overlap** → recurse into both children and `combine` the results.

Only `O(log n)` nodes are ever fully covered, which bounds the work.

## Complexity
| Operation     | Time      | Space |
|---------------|-----------|-------|
| build         | O(n)      | O(n)  |
| range query   | O(log n)  |       |
| point update  | O(log n)  |       |

## Extensions
- **Lazy propagation** for `O(log n)` *range* updates (add/assign over a whole range).
- **Fenwick tree** (see [../fenwick_tree](../fenwick_tree/notes.md)) is smaller and faster
  when you only need prefix sums.

## Interview talking points
- Range sum/min/max with updates; "range minimum query" (RMQ).
- Count of smaller numbers after self (via a value-indexed tree).
- When to choose a segment tree vs a Fenwick tree vs a sqrt-decomposition.

## Self-check
- [ ] I can explain the disjoint / covered / partial cases.
- [ ] I can implement build, query, and point update from memory.
- [ ] I know when lazy propagation is needed.
- [ ] I can pick between segment tree and Fenwick tree.
