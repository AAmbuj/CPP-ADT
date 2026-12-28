# Binary Heap / Priority Queue

A **binary heap** is a complete binary tree stored in an array, satisfying the **heap
property**: every parent compares "before" its children. With `std::less` (default) the
largest element sits at the root — a **max-heap**; use `std::greater` for a **min-heap**.
See [BinaryHeap.hpp](BinaryHeap.hpp).

## Array layout
For a node at index `i` (0-based):
- parent = `(i - 1) / 2`
- left child = `2i + 1`, right child = `2i + 2`

No pointers needed — the tree shape is implicit in the array.

## Core operations
- **push**: append at the end, then **sift up** while it beats its parent. O(log n).
- **pop**: move the last element to the root, shrink, then **sift down** to the larger
  child. O(log n).
- **build/heapify**: sift down from the last internal node backward. Surprisingly **O(n)**,
  not O(n log n) — most nodes are near the bottom and sift down only a little.

## Complexity
| Operation | Time     |
|-----------|----------|
| `top`     | O(1)     |
| `push`    | O(log n) |
| `pop`     | O(log n) |
| build     | O(n)     |

## Interview talking points
- **Heapsort**: build a heap, then pop repeatedly → O(n log n), in place, not stable.
- **Top-K** elements / **K closest** points: keep a size-K heap → O(n log k).
- **Merge K sorted lists**: min-heap of list heads.
- **Median of a stream**: two heaps (max-heap of lows, min-heap of highs).
- Why build-heap is O(n) (the sum `Σ n/2^h · h` converges).

## Self-check
- [ ] I can derive parent/child index formulas.
- [ ] I can implement sift-up and sift-down from memory.
- [ ] I can explain why heapify is O(n).
- [ ] I can solve top-K and streaming-median with heaps.
