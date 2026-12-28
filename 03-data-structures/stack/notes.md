# Stack (LIFO)

A **stack** is a Last-In-First-Out container: you only add (`push`) and remove (`pop`)
at one end (the **top**). This implementation is an **adapter** over
[DynamicArray](../dynamic_array/DynamicArray.hpp) — see [Stack.hpp](Stack.hpp) — which is
why its Bazel target declares a dependency on `//03-data-structures/dynamic_array`.

## Complexity
| Operation | Time           |
|-----------|----------------|
| `push`    | O(1) amortized |
| `pop`     | O(1)           |
| `top`     | O(1)           |

## Why build it as an adapter?
`std::stack` is a container adapter (default over `std::deque`). Reusing `DynamicArray`
shows how a higher-level ADT composes a lower-level one, and how Bazel expresses that with
a `deps` edge. Change the backing store in one place and the interface is unaffected.

## Interview talking points
- **Valid parentheses / balanced brackets** — canonical stack problem.
- **Min stack** — support `getMin()` in O(1) with an auxiliary stack.
- **Evaluate Reverse Polish Notation**; infix→postfix conversion.
- **Monotonic stack** — next greater element, largest rectangle in histogram.
- Function call stack & converting recursion to iteration with an explicit stack.

## Self-check
- [ ] I can validate balanced brackets using a stack.
- [ ] I can design a min-stack with O(1) `getMin`.
- [ ] I can solve "next greater element" with a monotonic stack.
