# Queue (FIFO)

A **queue** is a First-In-First-Out container: you add at the **back** (`enqueue`) and
remove from the **front** (`dequeue`). This implementation adapts
[SinglyLinkedList](../singly_linked_list/SinglyLinkedList.hpp) — see [Queue.hpp](Queue.hpp) —
so both ends are O(1) thanks to the list's tail pointer. Its Bazel target depends on
`//03-data-structures/singly_linked_list`.

## Complexity
| Operation  | Time |
|------------|------|
| `enqueue`  | O(1) |
| `dequeue`  | O(1) |
| `front`    | O(1) |

## Alternative implementations
- **Circular buffer (ring array):** fixed or growable array with `head`/`tail` indices
  modulo capacity. Cache-friendly and O(1) amortized — a great exercise (see below).
- **Two stacks:** amortized O(1) `dequeue` by moving between an "in" and "out" stack — a
  classic interview question.

## Interview talking points
- **BFS** on graphs/trees uses a queue; level-order traversal.
- **Sliding window maximum** uses a monotonic **deque**.
- Implement a queue using two stacks, and a stack using two queues.
- Bounded producer/consumer buffers use a circular queue.

## Self-check
- [ ] I can implement a queue with two stacks (amortized O(1)).
- [ ] I can implement a growable circular-buffer queue.
- [ ] I can run BFS using this queue.
