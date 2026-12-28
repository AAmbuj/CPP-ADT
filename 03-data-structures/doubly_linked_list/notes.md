# Doubly Linked List (and deque)

Each node stores a value plus **both** a `prev` and a `next` pointer. Keeping `head_` and
`tail_` pointers makes insertion and removal at **either end** O(1). See
[DoublyLinkedList.hpp](DoublyLinkedList.hpp). Because both ends are cheap, a doubly linked
list is a natural implementation of a **deque** (double-ended queue).

## Complexity
| Operation                | Time |
|--------------------------|------|
| `push_front`/`push_back` | O(1) |
| `pop_front`/`pop_back`   | O(1) |
| `front`/`back`           | O(1) |
| search / index           | O(n) |

Versus a singly linked list, the extra `prev` pointer costs memory but enables O(1)
`pop_back` and backward iteration. The iterator here is **bidirectional** (`++` and `--`).

## Design notes
- Real `std::list` uses a **sentinel** node so `end()` can be decremented and `insert`/
  `erase` need no null checks. This version keeps it simple with null-terminated ends.
- An **array-based deque** (growable ring buffer) is the cache-friendly alternative and a
  great exercise.

## Interview talking points
- Build an **LRU cache**: doubly linked list (recency order) + hash map (O(1) lookup).
- Implement a deque; sliding-window-maximum with a monotonic deque.
- Splice/erase in O(1) given a node pointer (why `std::list::erase` is O(1)).

## Self-check
- [ ] I can implement O(1) push/pop at both ends with correct pointer fix-ups.
- [ ] I can build an LRU cache using a list + map.
- [ ] I can explain why a sentinel node simplifies the code.
