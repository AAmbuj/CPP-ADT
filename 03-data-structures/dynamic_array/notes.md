# Dynamic Array (`std::vector` from scratch)

A **dynamic array** stores elements contiguously and grows automatically. It separates
two quantities:

- **size** — number of live (constructed) elements.
- **capacity** — number of allocated slots (may exceed size).

See the reference implementation in [DynamicArray.hpp](DynamicArray.hpp).

## Key idea: geometric growth
When `size == capacity` and you `push_back`, allocate a **larger** block (here `2x`),
move the old elements over, and free the old block. Doubling makes `n` appends cost
`O(n)` total, i.e. **amortized O(1)** per append.

## Complexity
| Operation            | Time (amortized) | Notes                              |
|----------------------|------------------|------------------------------------|
| `operator[]` / `at`  | O(1)             | `at` adds a bounds check           |
| `push_back`          | O(1) amortized   | O(n) on the resize step            |
| `pop_back`           | O(1)             |                                    |
| `insert`/`erase` mid | O(n)             | shifts trailing elements           |
| iteration            | O(n)             | cache-friendly, contiguous memory  |

Space: O(capacity). Growth wastes up to ~50% in the worst case — the classic
time/space trade-off.

## Why raw storage + placement `new`?
Using `new T[capacity]` would **default-construct** every slot, forcing `T` to be
default-constructible and doing wasted work. Instead we allocate raw bytes with
`::operator new` and construct each element in place with placement `new`, destroying
with an explicit `~T()`. This mirrors how `std::vector` really works.

## Interview talking points
- Explain **amortized analysis** of `push_back` (aggregate / accounting method).
- **Rule of 0/3/5**: this class manages a resource, so it defines the destructor,
  copy ctor, copy assignment, move ctor, and move assignment.
- `std::move_if_noexcept` during regrow preserves the **strong exception guarantee**:
  if `T`'s move can throw, we copy instead so a failure leaves the source intact.
- **Iterator/reference invalidation**: any reallocation invalidates all iterators,
  pointers, and references into the array.
- Contrast with `std::deque` (stable references, non-contiguous) and `std::list`.

## Self-check
- [ ] I can implement `push_back` with geometric growth from memory.
- [ ] I can explain why growth is amortized O(1), not O(1) worst case.
- [ ] I can write a correct move constructor and move assignment.
- [ ] I know which operations invalidate iterators.
