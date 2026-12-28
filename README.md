# CPP-ADT — C++ & DSA Interview-Mastery Course

A **code-first**, self-paced course that takes you from C++ fundamentals to expert level
and from DSA basics to cracking any C++/DSA interview. Every topic ships as a
**self-contained Bazel package** with a reference implementation, GoogleTest unit tests,
and notes.

```
bazel test //...              → 59/59 PASSED (C++17, GCC 13)
bazel test --config=asan //... → 59/59 PASSED (AddressSanitizer + UBSan)
```

---

## Quick start

```bash
# prerequisites: Bazel (bazelisk) + g++ 13 or clang++ 14
export BAZELISK_HOME="$PWD/.bazelisk-cache"
bazel --output_user_root="$PWD/.bazel-cache" test //...           # all tests
bazel --output_user_root="$PWD/.bazel-cache" test --config=asan //...  # + sanitizers
```

Bazel 7.4.1 and GoogleTest 1.15.2 are fetched automatically via Bzlmod the first time.
Caches live inside the workspace (`.bazel-cache/`, `.bazelisk-cache/`) so they persist.

---

## Course curriculum

The course is **mastery-based** — advance when tests + self-checks pass, not on a
calendar. Each module folder contains:
- **`<Name>.hpp`** — from-scratch implementation (generic, modern C++17)  
- **`BUILD.bazel`** — `cc_library` + `cc_test` wired to GoogleTest  
- **`tests/`** — unit tests (also used as verified worked examples)

Full roadmap with self-checks → [docs/roadmap.md](docs/roadmap.md)  
Complexity cheat sheet → [docs/complexity-cheatsheet.md](docs/complexity-cheatsheet.md)  
C++ interview notes → [docs/cpp-interview-notes.md](docs/cpp-interview-notes.md)  
Problem log (spaced repetition) → [docs/problem-log.md](docs/problem-log.md)

---

## Phase 1 — Modern C++ mastery ✅

| Module | Bazel target | Key concepts |
|--------|-------------|------|
| [Value categories](01-cpp-fundamentals/value_categories/) | `//01-cpp-fundamentals/value_categories` | lvalue/rvalue/xvalue · `std::move` · perfect forwarding · `std::forward` |
| [Smart pointers](01-cpp-fundamentals/smart_pointers/) | `//01-cpp-fundamentals/smart_pointers` | `unique_ptr` · `shared_ptr` ref-count · `weak_ptr` cycle-breaking |
| [Templates](01-cpp-fundamentals/templates/) | `//01-cpp-fundamentals/templates` | function/class templates · `if constexpr` · variadic + fold · CTAD · type traits |
| [Lambdas & STL](01-cpp-fundamentals/lambdas/) | `//01-cpp-fundamentals/lambdas` | captures · generic lambdas · `memoize` · `compose` · `std::function` |
| [Type deduction](01-cpp-fundamentals/type_deduction/) | `//01-cpp-fundamentals/type_deduction` | `auto` strips ref/const · `decltype` · `decltype(auto)` · **structured bindings** |
| [STL algorithms](01-cpp-fundamentals/stl_algorithms/) | `//01-cpp-fundamentals/stl_algorithms` | `nth_element` · `partial_sort` · `next_permutation` · `rotate` · `equal_range` |
| [Exception safety](01-cpp-fundamentals/exception_safety/) | `//01-cpp-fundamentals/exception_safety` | nothrow · strong (copy-and-swap) · basic · `noexcept` proven by trait |

## Phase 2 — Complexity & recursion ✅

| Module | Bazel target | Key concepts |
|--------|-------------|------|
| [Recursion](02-complexity-recursion/recursion/) | `//02-complexity-recursion/recursion` | fib naive/memo/iter · fast-power O(log n) · Hanoi 2ⁿ−1 · binary search |
| [Amortized analysis](02-complexity-recursion/amortized/) | `//02-complexity-recursion/amortized` | array growth ≤2n copies · bit counter ≤2n flips (proven by assertion loop) |

## Phase 3 — Data structures (from scratch) ✅

| Module | Bazel target | Complexity |
|--------|-------------|------|
| [Dynamic array](03-data-structures/dynamic_array/) | `//03-data-structures/dynamic_array` | O(1) amortized append |
| [Singly linked list](03-data-structures/singly_linked_list/) | `//03-data-structures/singly_linked_list` | O(1) head/tail · in-place reverse |
| [Doubly linked list](03-data-structures/doubly_linked_list/) | `//03-data-structures/doubly_linked_list` | O(1) both ends · bidirectional iterator |
| [Stack](03-data-structures/stack/) | `//03-data-structures/stack` | adapter over dynamic array |
| [Queue](03-data-structures/queue/) | `//03-data-structures/queue` | adapter over linked list |
| [Hash table](03-data-structures/hash_table/) | `//03-data-structures/hash_table` | separate chaining · load factor 0.75 · rehash |
| [Binary search tree](03-data-structures/binary_search_tree/) | `//03-data-structures/binary_search_tree` | 3-case delete · in-order = sorted |
| [AVL tree](03-data-structures/avl_tree/) | `//03-data-structures/avl_tree` | 4 rotations · guaranteed O(log n) |
| [Binary heap](03-data-structures/heap/) | `//03-data-structures/heap` | sift up/down · O(n) heapify |
| [Trie](03-data-structures/trie/) | `//03-data-structures/trie` | O(L) insert/contains/prefix |
| [Segment tree](03-data-structures/segment_tree/) | `//03-data-structures/segment_tree` | generic combine+identity · O(log n) query/update |
| [Fenwick tree](03-data-structures/fenwick_tree/) | `//03-data-structures/fenwick_tree` | `lowbit` trick · O(log n) prefix/range |
| [Union-find](03-data-structures/union_find/) | `//03-data-structures/union_find` | path halving + union by rank → O(α(n)) |
| [Graph](03-data-structures/graph/) | `//03-data-structures/graph` | adj-list · BFS · DFS · topo sort · Dijkstra |

## Phase 4 — Algorithms ✅

| Module | Bazel target | Algorithms |
|--------|-------------|------|
| [Sorting](04-algorithms/sorting/) | `//04-algorithms/sorting` | insertion · merge (stable) · quick (randomized) |
| [Binary search](04-algorithms/binary_search/) | `//04-algorithms/binary_search` | exact · lower/upper bound · rotated array · answer-space |
| [Two-pointer & sliding window](04-algorithms/two_pointer/) | `//04-algorithms/two_pointer` | two-sum · reverse · max-sum-k · min-subarray |
| [Backtracking](04-algorithms/backtracking/) | `//04-algorithms/backtracking` | subsets · permutations · combination sum · N-queens (92 solutions) |
| [Greedy](04-algorithms/greedy/) | `//04-algorithms/greedy` | jump game I/II · gas station · min rope (Huffman) · task scheduler |
| [Divide & conquer](04-algorithms/divide_conquer/) | `//04-algorithms/divide_conquer` | quick select O(n) · count inversions · max subarray D&C · majority element |
| [Dynamic programming](04-algorithms/dynamic_programming/) | `//04-algorithms/dynamic_programming` | knapsack · LIS · LCS · edit distance · coin change · interval DP |
| [Graph algorithms](04-algorithms/graph_algorithms/) | `//04-algorithms/graph_algorithms` | Bellman-Ford · Floyd-Warshall · Kruskal MST · Kosaraju SCC |
| [String algorithms](04-algorithms/strings/) | `//04-algorithms/strings` | KMP · Z-function · Rabin-Karp (rolling hash) |
| [Bit & number theory](04-algorithms/bit_math/) | `//04-algorithms/bit_math` | Kernighan count · XOR tricks · `pow_mod` · sieve · gcd/lcm |

## Phase 5 — Problem-solving patterns ✅

| Module | Bazel target | Patterns |
|--------|-------------|------|
| [Fast/slow pointers](05-patterns/fast_slow_pointers/) | `//05-patterns/fast_slow_pointers` | cycle detect · middle node · palindrome |
| [Monotonic stack/deque](05-patterns/monotonic_stack/) | `//05-patterns/monotonic_stack` | NGE · histogram · daily temps · sliding-window max |
| [Top-K heap](05-patterns/top_k_heap/) | `//05-patterns/top_k_heap` | k-th largest · k-closest · streaming median |
| [BFS grid patterns](05-patterns/bfs_patterns/) | `//05-patterns/bfs_patterns` | binary matrix path · islands · rotting oranges |
| [DP patterns](05-patterns/dp_patterns/) | `//05-patterns/dp_patterns` | house robber I/II · word break · palindromic substrings · decode ways |
| [Greedy intervals](05-patterns/greedy_intervals/) | `//05-patterns/greedy_intervals` | max non-overlapping · min meeting rooms · merge · min arrows |
| [Union-find patterns](05-patterns/union_find_patterns/) | `//05-patterns/union_find_patterns` | components · redundant edge · islands via DSU |

## Phase 6 — Interview prep ✅

| Module | Bazel target | Content |
|--------|-------------|------|
| [LRU Cache](06-interview-prep/lld/) | `//06-interview-prep/lld:lru_cache_test` | O(1) list+map · `splice` trick |
| [LFU Cache](06-interview-prep/lld/) | `//06-interview-prep/lld:lfu_cache_test` | O(1) three-map · `min_freq` |
| [Singleton](06-interview-prep/lld/) | `//06-interview-prep/lld:singleton_test` | Meyers' thread-safe static |
| [Rate limiter](06-interview-prep/lld/) | `//06-interview-prep/lld:rate_limiter_test` | token bucket · deterministic |
| [C++ trivia](06-interview-prep/cpp_trivia/) | `//06-interview-prep/cpp_trivia` | RAII · rule of 5 · move semantics · vtable · object slicing |
| [Design patterns](06-interview-prep/design_patterns/) | `//06-interview-prep/design_patterns` | Observer · Factory · Strategy · Builder |

## Phase 7 — Advanced templates & metaprogramming ✅

| Module | Bazel target | Techniques |
|--------|-------------|------|
| [SFINAE](07-advanced-templates/sfinae/) | `//07-advanced-templates/sfinae` | `enable_if_t` · `void_t` · detection idiom · tag dispatch |
| [CRTP](07-advanced-templates/crtp/) | `//07-advanced-templates/crtp` | `Comparable<D>` · `Countable<D>` · `Cloneable<D>` |
| [Type erasure & TypeList](07-advanced-templates/type_erasure/) | `//07-advanced-templates/type_erasure` | `AnyCallable<Sig>` concept/model · `TypeAt_t` · `TypeContains_v` |

## Phase 8 — Modern C++17 features ✅

| Module | Bazel target | Features |
|--------|-------------|------|
| [std::variant & std::visit](08-modern-cpp/variant_visit/) | `//08-modern-cpp/variant_visit` | `overloaded{...}` CTAD · `get_if` · mutating visit |
| [std::optional, string\_view, any](08-modern-cpp/optional_string_view/) | `//08-modern-cpp/optional_string_view` | monadic chain · zero-alloc trim · `bad_any_cast` |
| [constexpr & TMP](08-modern-cpp/constexpr_tmp/) | `//08-modern-cpp/constexpr_tmp` | `static_assert` · UDLs · `FibTMP<N>` · `IPowTMP<B,E>` · `if constexpr` |
| [C++17 essentials](08-modern-cpp/cpp17_essentials/) | `//08-modern-cpp/cpp17_essentials` | **copy elision (RVO)** · **`noexcept`** · `[[nodiscard]]` · `[[maybe_unused]]` · `inline` vars |

## Phase 9 — Concurrency ✅

| Module | Bazel target | Content |
|--------|-------------|------|
| [Thread basics](09-concurrency/thread_basics/) | `//09-concurrency/thread_basics` | `std::thread` · `mutex` · `lock_guard` · `ThreadSafeStack` |
| [Atomic & condition\_variable](09-concurrency/atomic_condvar/) | `//09-concurrency/atomic_condvar` | `fetch_add` · CAS loop · `SpinLock` · `BoundedQueue` |
| [Futures & thread pool](09-concurrency/async_futures/) | `//09-concurrency/async_futures` | `std::async` · `promise/future` · exception propagation · `ThreadPool` |

## Phase 10 — Object-Oriented Programming ✅

| Module | Bazel target | Concepts |
|--------|-------------|------|
| [Encapsulation & inheritance](10-oop/encapsulation_inheritance/) | `//10-oop/encapsulation_inheritance` | invariants · IS-A hierarchy · `override`/`final` · `protected` |
| [Polymorphism & RTTI](10-oop/polymorphism_rtti/) | `//10-oop/polymorphism_rtti` | pure virtual · abstract class · `dynamic_cast` · `typeid` · covariant return |
| [Operator overloading & composition](10-oop/operator_overloading/) | `//10-oop/operator_overloading` | `Vector2D` ops · HAS-A `Car+Engine` · multiple inheritance · **diamond + virtual base** |

---

## Complete test count

```
bazel test //...              → 59 / 59 PASSED
bazel test --config=asan //... → 59 / 59 PASSED
```

Covers: 6 Phase-1 fundamentals · 2 Phase-2 complexity · 14 Phase-3 data structures ·
10 Phase-4 algorithms · 7 Phase-5 patterns · 6 Phase-6 interview prep ·
3 Phase-7 advanced templates · 4 Phase-8 C++17 features · 3 Phase-9 concurrency ·
3 Phase-10 OOP = **59 Bazel test targets**.

## References

CLRS · Stroustrup, *The C++ Programming Language* · Meyers, *Effective Modern C++* ·
*Cracking the Coding Interview* · *Elements of Programming Interviews in C++* ·
practice on LeetCode / NeetCode / Codeforces.


A **code-first** course that takes you from C++ fundamentals to expert level, and from
DSA basics to cracking any C++/DSA interview. Every topic ships as a self-contained
**Bazel module** with:

- **notes.md** — the concept, complexity, and interview talking points
- **a from-scratch reference implementation** (generic, modern C++17)
- **exercises/** — problems to implement and solve yourself
- **tests/** — GoogleTest unit tests that also run clean under AddressSanitizer

## Quick start

Prerequisites: a C++17 compiler and [Bazel](https://bazel.build) (via `bazelisk`).

```bash
# Build & test everything
bazel test //...

# Run a single module
bazel test //03-data-structures/dynamic_array:dynamic_array_test

# Run every test under AddressSanitizer + UBSan
bazel test --config=asan //...
```

Bazel is pinned in [.bazelversion](.bazelversion), and GoogleTest is fetched through
Bzlmod ([MODULE.bazel](MODULE.bazel)), so the first build downloads them automatically.

## How to use the course

1. Read the module's `notes.md`.
2. Study the reference implementation.
3. Do the `exercises/` — write the code **and** tests — until `bazel test` is green.
4. Tick the self-check boxes; log solved problems in [docs/problem-log.md](docs/problem-log.md).
5. Advance when tests + checklist pass. Pacing is **mastery-based**, not calendar-based.

Full curriculum: [docs/roadmap.md](docs/roadmap.md) ·
Cheat sheet: [docs/complexity-cheatsheet.md](docs/complexity-cheatsheet.md) ·
C++ gotchas: [docs/cpp-interview-notes.md](docs/cpp-interview-notes.md)

## Progress tracker

**Phase 0 — Tooling** ✅ Bazel + Bzlmod build · GoogleTest · sanitizer config

**Phase 1 — Modern C++ mastery** ✅
- [x] [Value categories](01-cpp-fundamentals/value_categories/) — lvalue/rvalue/xvalue, perfect forwarding, `std::forward`
- [x] [Smart pointers](01-cpp-fundamentals/smart_pointers/) — `unique_ptr` (exclusive), `shared_ptr` (ref-counted), `weak_ptr` (cycle-breaking)
- [x] [Templates](01-cpp-fundamentals/templates/) — type deduction, `if constexpr`, variadic + fold expressions, CTAD, type traits
- [x] [Lambdas & STL](01-cpp-fundamentals/lambdas/) — capture modes, generic lambdas, memoize, compose, `std::function`
- [x] [STL algorithms](01-cpp-fundamentals/stl_algorithms/) — `nth_element`, `partial_sort`, `next_permutation`, `rotate`, `partial_sum`, `equal_range`, `merge`
- [x] [Exception safety](01-cpp-fundamentals/exception_safety/) — nothrow/strong/basic guarantees; copy-and-swap; `Buffer` with ASan-clean rule of 5

**Phase 2 — Complexity & recursion** ✅
- [x] [Recursion](02-complexity-recursion/recursion/) — fib (naive/memo/iter), fast-power O(log n), binary search, Hanoi, flatten, stair-ways
- [x] [Amortized analysis](02-complexity-recursion/amortized/) — geometric-growth array (≤2n copies) and binary counter (≤2n flips) proven by tests

**Phase 3 — Data structures (from scratch)**
- [x] [Dynamic array](03-data-structures/dynamic_array/)
- [x] [Singly linked list](03-data-structures/singly_linked_list/)
- [x] [Stack](03-data-structures/stack/)
- [x] [Queue](03-data-structures/queue/)
- [x] [Hash table](03-data-structures/hash_table/) (separate chaining)
- [x] [Binary search tree](03-data-structures/binary_search_tree/)
- [x] [Binary heap / priority queue](03-data-structures/heap/)
- [x] [Doubly linked list](03-data-structures/doubly_linked_list/)
- [x] [AVL tree](03-data-structures/avl_tree/) (self-balancing BST)
- [x] [Trie](03-data-structures/trie/)
- [x] [Segment tree](03-data-structures/segment_tree/) (range query + point update)
- [x] [Fenwick tree / BIT](03-data-structures/fenwick_tree/)
- [x] [Union-find / DSU](03-data-structures/union_find/)
- [x] [Graph](03-data-structures/graph/) (BFS · DFS · topo sort · Dijkstra)

**Phase 4 — Algorithms**
- [x] [Sorting](04-algorithms/sorting/) (insertion / merge / quick)
- [x] [Binary search](04-algorithms/binary_search/) (exact, lower/upper bound, rotated, answer-space)
- [x] [Two-pointer & sliding window](04-algorithms/two_pointer/)
- [x] [Backtracking](04-algorithms/backtracking/) (subsets, permutations, combination sum, N-queens)
- [x] [Greedy](04-algorithms/greedy/) (jump game I/II, gas station, min rope cost, task scheduler)
- [x] [Divide & conquer](04-algorithms/divide_conquer/) (quick select, count inversions, max subarray, majority element)
- [x] [Dynamic programming](04-algorithms/dynamic_programming/) (1D/2D, knapsack, LIS, LCS, edit distance, coin change, interval)
- [x] [Graph algorithms](04-algorithms/graph_algorithms/) (Bellman-Ford, Floyd-Warshall, Kruskal MST, Kosaraju SCC)
- [x] [String algorithms](04-algorithms/strings/) (KMP, Z-function, Rabin-Karp)
- [x] [Bit manipulation & number theory](04-algorithms/bit_math/) (sieve, gcd, pow_mod, XOR tricks)

**Phase 10 — Object-Oriented Programming** ✅
- [x] [Encapsulation & inheritance](10-oop/encapsulation_inheritance/) — private invariants (`BankAccount`); IS-A hierarchy (`Animal` → `Dog`/`Cat`/`LoudCat`); `override`/`final`; `protected` access; template method pattern
- [x] [Polymorphism & RTTI](10-oop/polymorphism_rtti/) — pure virtual abstract `Shape`; vtable dispatch; multiple interfaces; covariant return; `dynamic_cast`; `typeid` static vs dynamic type
- [x] [Operator overloading & composition](10-oop/operator_overloading/) — `Vector2D` (arithmetic, unary, `==`, stream, friend `*`); HAS-A (`Car`+`Engine`); multiple inheritance; diamond fixed by `virtual` base class

**Phase 9 — Concurrency** ✅
- [x] [Thread basics](09-concurrency/thread_basics/) — `std::thread` + `join`; `std::mutex` + `lock_guard` (RAII); `ThreadSafeCounter`; `ThreadSafeStack<T>`
- [x] [Atomic & condition_variable](09-concurrency/atomic_condvar/) — `fetch_add` (relaxed), CAS loop, `SpinLock` via `atomic_flag`; `BoundedQueue<T>` (producer/consumer via `condition_variable` + predicate)
- [x] [Futures & thread pool](09-concurrency/async_futures/) — `std::async`, `promise/future` communication, exception propagation; `ThreadPool` (pre-spawned workers + `packaged_task` + `std::function` queue)

**Phase 7 — Advanced templates & metaprogramming** ✅
- [x] [SFINAE](07-advanced-templates/sfinae/) — `enable_if_t`, `void_t`, detection idiom, tag dispatch
- [x] [CRTP](07-advanced-templates/crtp/) — `Comparable<D>` (all 6 operators from `<`), `Countable<D>`, `Cloneable<D>`
- [x] [Type erasure](07-advanced-templates/type_erasure/) — `AnyCallable<Sig>` (concept/model pattern); `TypeList<Ts...>` TMP

**Phase 8 — Modern C++17 features** ✅
- [x] [`std::variant` & `std::visit`](08-modern-cpp/variant_visit/) — `overloaded{...}` CTAD helper, `get_if`, mutating visit
- [x] [`std::optional`, `string_view`, `any`](08-modern-cpp/optional_string_view/) — monadic chain, trim/count via view, `bad_any_cast`
- [x] [`constexpr` & TMP](08-modern-cpp/constexpr_tmp/) — `constexpr` fib/pow/strlen verified by `static_assert`; UDLs `_KB`/`_MB`; `FibTMP<N>`, `IPowTMP<B,E>`, `if constexpr`
- [x] [LRU Cache](06-interview-prep/lld/LRUCache.hpp) — O(1) get/put via list + hash map
- [x] [LFU Cache](06-interview-prep/lld/LFUCache.hpp) — O(1) get/put with frequency + recency tracking
- [x] [Singleton](06-interview-prep/lld/Singleton.hpp) — Meyers' thread-safe singleton (function-local static)
- [x] [Token Bucket Rate Limiter](06-interview-prep/lld/RateLimiter.hpp) — deterministic, clock-independent
- [x] [C++ Trivia](06-interview-prep/cpp_trivia/cpp_trivia.hpp) — RAII, rule of 5, move semantics, virtual dispatch, object slicing
- [x] [Fast/slow pointers](05-patterns/fast_slow_pointers/) — cycle detection, middle, palindrome
- [x] [Monotonic stack/deque](05-patterns/monotonic_stack/) — NGE, histogram, daily temps, sliding max
- [x] [Top-K heap](05-patterns/top_k_heap/) — kth largest, k-closest, streaming median
- [x] [BFS patterns (grid)](05-patterns/bfs_patterns/) — binary matrix path, islands, rotting oranges
- [x] [DP patterns](05-patterns/dp_patterns/) — house robber (I+II), word break, palindromes, decode ways
- [x] [Greedy intervals](05-patterns/greedy_intervals/) — max non-overlapping, meeting rooms, merge, arrows
- [x] [Union-find patterns](05-patterns/union_find_patterns/) — components, redundant edge, islands via DSU

## Module index

| Module | Bazel target | Notes |
|--------|--------------|-------|
| Dynamic array | `//03-data-structures/dynamic_array` | [notes](03-data-structures/dynamic_array/notes.md) |
| Singly linked list | `//03-data-structures/singly_linked_list` | [notes](03-data-structures/singly_linked_list/notes.md) |
| Stack | `//03-data-structures/stack` | [notes](03-data-structures/stack/notes.md) |
| Queue | `//03-data-structures/queue` | [notes](03-data-structures/queue/notes.md) |
| Hash table | `//03-data-structures/hash_table` | [notes](03-data-structures/hash_table/notes.md) |
| Binary search tree | `//03-data-structures/binary_search_tree` | [notes](03-data-structures/binary_search_tree/notes.md) |
| Binary heap | `//03-data-structures/heap` | [notes](03-data-structures/heap/notes.md) |
| Doubly linked list | `//03-data-structures/doubly_linked_list` | [notes](03-data-structures/doubly_linked_list/notes.md) |
| AVL tree | `//03-data-structures/avl_tree` | [notes](03-data-structures/avl_tree/notes.md) |
| Trie | `//03-data-structures/trie` | [notes](03-data-structures/trie/notes.md) |
| Segment tree | `//03-data-structures/segment_tree` | [notes](03-data-structures/segment_tree/notes.md) |
| Fenwick tree | `//03-data-structures/fenwick_tree` | [notes](03-data-structures/fenwick_tree/notes.md) |
| Union-find | `//03-data-structures/union_find` | [notes](03-data-structures/union_find/notes.md) |
| Graph | `//03-data-structures/graph` | [notes](03-data-structures/graph/notes.md) |
| Sorting | `//04-algorithms/sorting` | [notes](04-algorithms/sorting/notes.md) |
| Value categories | `//01-cpp-fundamentals/value_categories` | lvalue/rvalue/xvalue, `std::forward` |
| Smart pointers | `//01-cpp-fundamentals/smart_pointers` | unique\_ptr, shared\_ptr, weak\_ptr |
| Templates | `//01-cpp-fundamentals/templates` | if constexpr, variadic, CTAD |
| Lambdas & STL | `//01-cpp-fundamentals/lambdas` | captures, memoize, compose |
| Recursion | `//02-complexity-recursion/recursion` | fib×3, fast-power, Hanoi, flatten |
| Amortized analysis | `//02-complexity-recursion/amortized` | array growth, bit counter |
| Binary search | `//04-algorithms/binary_search` | lower/upper bound, rotated, answer-space |
| Two-pointer & sliding window | `//04-algorithms/two_pointer` | — |
| Backtracking | `//04-algorithms/backtracking` | subsets, perms, N-queens |
| Dynamic programming | `//04-algorithms/dynamic_programming` | 7 canonical patterns |
| Graph algorithms | `//04-algorithms/graph_algorithms` | BF, FW, Kruskal, Kosaraju |
| String algorithms | `//04-algorithms/strings` | KMP, Z, Rabin-Karp |
| Bit & math | `//04-algorithms/bit_math` | sieve, gcd, pow\_mod, XOR |
| Fast/slow pointers | `//05-patterns/fast_slow_pointers` | cycle, middle, palindrome |
| Monotonic stack/deque | `//05-patterns/monotonic_stack` | NGE, histogram, sliding max |
| Top-K heap | `//05-patterns/top_k_heap` | kth largest, k-closest, median stream |
| BFS patterns | `//05-patterns/bfs_patterns` | grid path, islands, rotting oranges |
| DP patterns | `//05-patterns/dp_patterns` | house robber, word break, decode |
| Greedy intervals | `//05-patterns/greedy_intervals` | meetings, merge, arrows |
| Union-find patterns | `//05-patterns/union_find_patterns` | components, redundant edge, islands |
| LRU Cache | `//06-interview-prep/lld:lru_cache_test` | O(1) list + hash map |
| LFU Cache | `//06-interview-prep/lld:lfu_cache_test` | O(1) freq + recency |
| Singleton | `//06-interview-prep/lld:singleton_test` | Meyers' thread-safe |
| Rate Limiter | `//06-interview-prep/lld:rate_limiter_test` | token bucket |
| Design patterns | `//06-interview-prep/design_patterns` | Observer, Factory, Strategy, Builder |
| Greedy | `//04-algorithms/greedy` | jump game, gas station, Huffman |
| Divide & conquer | `//04-algorithms/divide_conquer` | quick select, inversions, D&C max-subarray |
| STL algorithms | `//01-cpp-fundamentals/stl_algorithms` | nth\_element, permutations, merge |
| Exception safety | `//01-cpp-fundamentals/exception_safety` | strong guarantee, copy-and-swap |
| Encapsulation & inheritance | `//10-oop/encapsulation_inheritance` | invariants, override, final |
| Polymorphism & RTTI | `//10-oop/polymorphism_rtti` | dynamic\_cast, typeid, abstract |
| Operator overloading | `//10-oop/operator_overloading` | Vector2D, composition, diamond |
| SFINAE | `//07-advanced-templates/sfinae` | enable\_if, void\_t, tag dispatch |
| CRTP | `//07-advanced-templates/crtp` | static polymorphism |
| Type erasure | `//07-advanced-templates/type_erasure` | AnyCallable, TypeList |
| variant/visit | `//08-modern-cpp/variant_visit` | overloaded CTAD, get\_if |
| optional/string\_view | `//08-modern-cpp/optional_string_view` | chaining, trim, any |
| constexpr & TMP | `//08-modern-cpp/constexpr_tmp` | static\_assert, UDLs, FibTMP |
| Thread basics | `//09-concurrency/thread_basics` | mutex, lock\_guard, safe stack |
| Atomic & condvar | `//09-concurrency/atomic_condvar` | fetch\_add, CAS, BoundedQueue |
| Futures & pool | `//09-concurrency/async_futures` | async, promise, ThreadPool |

## Repo layout

```
CPP-ADT/
  MODULE.bazel            # Bzlmod module + GoogleTest dependency
  .bazelrc .bazelversion  # C++17 flags, asan config, pinned Bazel
  docs/                   # roadmap, cheat sheets, interview notes, problem log
  01-cpp-fundamentals/    # (Phase 1)
  02-complexity-recursion/# (Phase 2)
  03-data-structures/     # one Bazel package per ADT
  04-algorithms/          # one Bazel package per algorithm family
  05-patterns/ 06-interview-prep/
```

Each module package contains `BUILD.bazel` (a `cc_library` + `cc_test`), a header, a
`notes.md`, `tests/`, and `exercises/`.

## References

CLRS · Stroustrup, *The C++ Programming Language* · Meyers, *Effective Modern C++* ·
*Cracking the Coding Interview* · *Elements of Programming Interviews in C++* ·
practice on LeetCode / NeetCode / Codeforces.
