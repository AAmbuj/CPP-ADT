# Fenwick Tree / Binary Indexed Tree (BIT)

A **Fenwick tree** answers **prefix-sum queries** and applies **point updates** in `O(log n)`
with just an array — no pointers, no recursion. See [FenwickTree.hpp](FenwickTree.hpp).

## The bit trick
Every index `i` (1-based) is *responsible for* exactly `lowbit(i) = i & (-i)` elements
ending at `i`. This isolates the lowest set bit of `i` using two's-complement negation.

- **`add(i, δ)`**: start at `i`, add δ to `tree[i]`, then jump to the next responsible
  ancestor by adding `lowbit(i)`. Repeats `O(log n)` times.
- **`prefix(i)`**: start at `i`, accumulate `tree[i]`, then jump to the previous
  responsible ancestor by *stripping* `lowbit(i)`. Repeats `O(log n)` times.

Range query `[l, r]` = `prefix(r) - prefix(l-1)`.

## Complexity
| Operation     | Time     | Space |
|---------------|----------|-------|
| build         | O(n log n) | O(n)|
| point update  | O(log n) |       |
| prefix query  | O(log n) |       |
| range query   | O(log n) |       |

## Fenwick vs segment tree
Use a Fenwick tree when you only need prefix sums / range sums. It's **2× faster in
practice** (simpler loop, better cache), uses half the memory, and is about 10 lines of
code. Use a segment tree when you need non-invertible operations (min/max) or range updates
with lazy propagation.

## Interview talking points
- Count inversions using a Fenwick tree (merge-sort alternative).
- 2D Fenwick trees for rectangle sum queries.
- "Range sum queries with updates" — classic direct application.

## Self-check
- [ ] I can derive the `lowbit` trick and explain why it works.
- [ ] I can implement `add` and `prefix` from memory (about 6 lines each).
- [ ] I can count inversions using a BIT.
- [ ] I know when to prefer a Fenwick tree over a segment tree.
