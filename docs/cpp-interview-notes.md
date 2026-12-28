# C++ interview notes & gotchas

A running bank of the language questions that come up again and again. Turn each into a
flashcard.

## Object lifetime & the special members
- **Rule of 0/3/5**: if you define any of destructor, copy ctor, copy assignment, move
  ctor, or move assignment, you usually need to reason about all five. Prefer the *rule
  of zero* (own resources via `vector`/`unique_ptr` so the compiler-generated ones work).
- Declaring a destructor **suppresses** the implicit move operations.
- A **virtual destructor** is required when deleting a derived object through a base
  pointer; otherwise → undefined behavior.

## Move semantics
- `std::move` is just a cast to an rvalue reference — it moves nothing by itself.
- After a move, the source is in a **valid but unspecified** state.
- `std::move_if_noexcept` lets containers keep the **strong exception guarantee** when
  reallocating (copy instead of throwing move).
- **Perfect forwarding**: `template<class T> void f(T&& x){ g(std::forward<T>(x)); }`
  (`T&&` here is a *forwarding reference*, not an rvalue reference).

## Polymorphism
- **Object slicing**: assigning a derived object to a base *value* drops the derived part.
- Static vs dynamic dispatch; the **vtable** and `vptr`; cost of `virtual`.
- Don't call virtual functions from constructors/destructors (dispatches to the current
  type, not the most-derived).

## Common undefined behavior
- Out-of-bounds access; use-after-free; dangling references/iterators.
- **Iterator invalidation**: `vector` reallocation invalidates all iterators/refs;
  `erase` invalidates from the erased point.
- Signed integer overflow; reading an uninitialized variable; returning a reference to a
  local.

## `const`, references, pointers
- `const T*` (pointee const) vs `T* const` (pointer const) vs `const T* const`.
- Prefer references for non-null, non-rebindable; pointers when null/reseating is needed.
- `constexpr` (compile-time) vs `const` (immutable); mark things `noexcept` when true.

## STL know-how
- `vector` (contiguous, cache-friendly) vs `deque` (stable refs, block storage) vs
  `list` (O(1) splice, no random access).
- `map`/`set` (balanced BST, ordered, O(log n)) vs `unordered_map`/`unordered_set`
  (hash, average O(1), needs a good `std::hash`).
- `emplace_back` constructs in place (avoids a temporary) vs `push_back`.
- `reserve` to avoid repeated reallocations when the size is known.

## Design (low-level / OOD)
- **SOLID** principles; composition over inheritance.
- Classics: LRU cache (hash map + doubly linked list), parking lot, elevator, rate
  limiter, thread-safe singleton (Meyers' singleton via function-local `static`).

## Rapid-fire questions to be able to answer
- What is RAII? Give an example.
- Difference between `struct` and `class` in C++? (default access.)
- What does `explicit` do? When to use it?
- `new`/`delete` vs `malloc`/`free`? (constructors/destructors.)
- How does `shared_ptr` track ownership? What is a `weak_ptr` for? (breaking cycles.)
- What is the most-vexing parse?
