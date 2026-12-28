# Binary Search Tree (BST)

A **BST** keeps keys ordered: for every node, the left subtree holds smaller keys and the
right subtree holds larger ones. That invariant makes search, insert, and delete run in
time proportional to the tree's **height**. See [BinarySearchTree.hpp](BinarySearchTree.hpp).
An **in-order** traversal visits keys in sorted order.

## Complexity
| Operation | Balanced   | Worst (skewed) |
|-----------|------------|----------------|
| search    | O(log n)   | O(n)           |
| insert    | O(log n)   | O(n)           |
| erase     | O(log n)   | O(n)           |

Inserting already-sorted data into a plain BST produces a "linked list" of height `n` —
the motivation for **self-balancing** trees.

## Deleting a node — three cases
1. **Leaf**: just detach it.
2. **One child**: replace the node with that child.
3. **Two children**: replace the node's value with its **in-order successor** (the minimum
   of the right subtree), then delete that successor (which has no left child).

This implementation uses a `Node**` "slot" pointer so the same code updates a child link
or the root uniformly.

## Balancing (next steps)
- **AVL**: strict height balance via rotations; fast lookups.
- **Red-black**: looser balance, fewer rotations on write; used by `std::map`/`std::set`.
- **Treap / skip list**: randomized balance, simpler to implement.

## Interview talking points
- Validate a BST (min/max bounds, or in-order must be strictly increasing).
- Lowest common ancestor in a BST; k-th smallest via in-order.
- Convert a sorted array to a height-balanced BST.
- Why `std::map` is a red-black tree and what that guarantees.

## Self-check
- [ ] I can implement all three delete cases from memory.
- [ ] I can validate a BST correctly (watch duplicate/edge bounds).
- [ ] I can explain why skewed trees degrade to O(n) and how balancing fixes it.
- [ ] I can find the k-th smallest element with in-order traversal.
