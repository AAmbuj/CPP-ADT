# Singly Linked List

A chain of heap-allocated **nodes**, each holding a value and a pointer to the next node.
This implementation keeps both a `head_` and a `tail_` pointer plus a cached `size_`.
See [SinglyLinkedList.hpp](SinglyLinkedList.hpp).

## Complexity
| Operation        | Time | Why                                   |
|------------------|------|---------------------------------------|
| `push_front`     | O(1) | splice at head                        |
| `push_back`      | O(1) | tail pointer avoids walking the list  |
| `pop_front`      | O(1) | unlink head                           |
| `pop_back`       | O(n) | singly linked: no previous pointer    |
| `contains`/index | O(n) | must walk the chain                   |
| `reverse`        | O(n) | one pass, O(1) extra space            |

Space: O(n) nodes, each with pointer overhead. Unlike a dynamic array, nodes are **not**
contiguous, so iteration is cache-unfriendly, but references/iterators stay valid across
insertions and removals elsewhere in the list.

## Interview talking points
- **Reverse a linked list** (iterative three-pointer + recursive) — a must-know.
- **Floyd's cycle detection** (tortoise and hare) for loop detection / middle node.
- Why `pop_back` is O(n) here and O(1) in a **doubly** linked list.
- Dummy/sentinel head node to simplify insert/delete edge cases.
- Memory ownership: every `new` in a node has a matching `delete` in `clear`/`pop_front`
  (verified under AddressSanitizer via `bazel test --config=asan`).

## Self-check
- [ ] I can reverse a list in place from memory.
- [ ] I can detect a cycle in O(1) space.
- [ ] I can find the k-th node from the end in one pass.
- [ ] I can explain the trade-offs vs a dynamic array.
