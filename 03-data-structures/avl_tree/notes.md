# AVL Tree (self-balancing BST)

A plain [binary search tree](../binary_search_tree/notes.md) degrades to a linked list
(height `n`) on sorted input. An **AVL tree** fixes this by enforcing an invariant after
every modification: for **every** node, the heights of its left and right subtrees differ
by at most 1. That guarantees height `O(log n)` and therefore `O(log n)` operations. See
[AVLTree.hpp](AVLTree.hpp).

## Balance factor & rotations
`balance_factor(n) = height(left) - height(right)`; it must stay in `{-1, 0, +1}`.
When an insert/erase pushes it to `±2`, one of four rotations restores balance:

| Case | Shape        | Fix                                   |
|------|--------------|---------------------------------------|
| LL   | left-left    | rotate right                          |
| RR   | right-right  | rotate left                           |
| LR   | left-right   | rotate left(child), then rotate right |
| RL   | right-left   | rotate right(child), then rotate left |

Each fix-up walks back up the recursion updating heights — `O(log n)` rotations total.

## Complexity (guaranteed, not just average)
| Operation | Time     |
|-----------|----------|
| search    | O(log n) |
| insert    | O(log n) |
| erase     | O(log n) |

## AVL vs red-black
- **AVL** is more strictly balanced → **faster lookups**, but more rotations on writes.
- **Red-black** trees allow more imbalance → **fewer rotations on writes**; this is what
  `std::map` / `std::set` use. Both are `O(log n)`.

## Interview talking points
- Draw the four rotation cases and explain when each applies.
- Why insert into a plain BST in sorted order is `O(n)` per op, and how balancing fixes it.
- When you'd pick a hash map over a balanced tree (unordered vs ordered, worst-case bounds).

## Self-check
- [ ] I can compute balance factors and pick the correct rotation.
- [ ] I can implement single and double rotations from memory.
- [ ] I can explain the AVL-vs-red-black trade-off.
