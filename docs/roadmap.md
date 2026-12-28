# Roadmap — from beginner to C++/DSA interview expert

Work top to bottom. Each phase lists what to master; check items off as their tests and
self-checks pass. Pacing is **mastery-based** — advance when you can rebuild the concept
from memory and pass the module tests, not after a fixed number of days.

## Phase 0 — Tooling ✅
- [x] Bazel + Bzlmod build (`MODULE.bazel`), GoogleTest, `--config=asan`
- [x] `bazel test //...` green; one worked module as the template

## Phase 1 — Modern C++ mastery
## Phase 1 — Modern C++ mastery ✅
- [x] Value categories — lvalue / rvalue / xvalue; `T&&` forwarding references; `std::move` vs `std::forward`
- [x] Smart pointers — `unique_ptr` (exclusive, non-copyable), `shared_ptr` (ref-count), `weak_ptr` (cycle-breaking); all verified under ASan
- [x] Templates — function + class templates, partial specialisation, `if constexpr`, variadic + C++17 fold expressions, CTAD, `is_container_v` type trait
- [x] Lambdas & STL algorithms — capture-by-value vs capture-by-reference, generic lambda, `memoize` (shared-ptr + closure), `compose`, `std::function` as type-erased callable; `map_vec`/`filter_vec`/`fold_left`/`sort_by`
- [x] **STL algorithms deep dive** — `nth_element` O(n) vs `partial_sort` O(n log k); `next_permutation`; `rotate`; `partial_sum`/`inner_product`; `equal_range` O(log n) count; `merge` O(m+n); `stable_partition_copy`
- [x] **Exception safety** — nothrow (`noexcept safe_swap`); strong (`StrongVector` via copy-and-swap, `BombingCopy` simulates mid-op throw); `Buffer` rule-of-5 with copy-and-swap `operator=`; move is noexcept verified by trait
- [x] **Type deduction & structured bindings** — `auto` strips ref/const (same as template T); `auto&` preserves; `const auto&` extends temporary lifetime; `decltype(x)` vs `decltype((x))` (double-parens → lvalue ref); `decltype(auto)` preserves ref-qualifiers where `auto` strips them; trailing return `-> decltype(a+b)`; **structured bindings** `auto [a,b]=pair/tuple/aggregate/array`; range-for with `const auto& [key,val]`

## Phase 2 — Complexity & recursion ✅
- [x] Recursion — Fibonacci (naïve O(2^n) / memoised O(n) / iterative O(n)); fast-power O(log n); recursive binary search; Tower of Hanoi (2^n-1 moves); flatten; stair-ways (same recurrence as fib)
- [x] Amortized analysis — geometric-growth array (`push_back` total copies ≤ 2n proven by loop assertion); binary counter (total flips ≤ 2n; single worst-case increment 0111→1000 = 4 flips verified)

## Phase 3 — Data structures (implement each from scratch)
- [x] Dynamic array (`std::vector`) — geometric growth, amortized O(1) append
- [x] Singly linked list — head/tail, reverse, cycle detection
- [x] Stack (adapter) — monotonic-stack problems
- [x] Queue (adapter) — BFS, two-stack queue, circular buffer
- [x] Hash table — separate chaining, load factor, rehash (open addressing = exercise)
- [x] Binary search tree — 3-case delete, in-order sort (balancing next)
- [x] Heap / priority queue — sift up/down, O(n) heapify, heapsort
- [x] Doubly linked list — O(1) push/pop both ends, bidirectional iterator
- [x] AVL tree — 4 rotations, guaranteed O(log n), balance invariant verified
- [x] Trie — insert / contains / starts_with in O(L)
- [x] Segment tree — generic combine + identity; sum, min, max, gcd all work
- [x] Fenwick tree (BIT) — prefix sum + range query in O(log n)
- [x] Union-find (DSU) — path halving + union by rank → O(α(n))
- [x] Graph — adjacency list; BFS, DFS, Kahn's topo sort, Dijkstra

## Phase 4 — Algorithms ✅
- [x] Sorting — insertion, merge, quick (randomized); lower bound `Ω(n log n)`
- [x] Binary search — exact, lower/upper bound, rotated array, answer-space
- [x] Two pointers & sliding window — two-sum, reverse, max-sum-k, min-subarray
- [x] Backtracking — subsets (unique), permutations, combination sum, N-queens
- [x] **Greedy** — jump game I & II (reachability/min-jumps); gas station (single-pass); min rope cost (Huffman greedy); task scheduler (formula)
- [x] **Divide & conquer** — quick select O(n) avg; count inversions via merge sort; max subarray D&C (T(n)=2T(n/2)+O(n) → O(n log n)); majority element (Boyer-Moore voting); fast pow
- [x] Dynamic programming — max profit, stairs, 0/1 knapsack, LIS (O(n log n)), LCS, edit distance, coin change, unique paths, interval DP (burst balloons)
- [x] Graph — Bellman-Ford (neg weights), Floyd-Warshall (APSP), Kruskal (MST), Kosaraju (SCC)
- [x] Strings — KMP (LPS + search), Z-function, Rabin-Karp (rolling hash)
- [x] Bit & number theory — Kernighan bit count, XOR tricks, pow_mod, sieve, gcd/lcm

## Phase 5 — Problem-solving patterns ✅
- [x] Fast/slow pointers — has_cycle, cycle_start, middle_node, is_palindrome
- [x] Monotonic stack/deque — NGE, daily temperatures, histogram rectangle, sliding-window max
- [x] Top-K heap — k-th largest, k closest points, streaming median (two heaps)
- [x] BFS grid patterns — binary matrix shortest path, number of islands, rotting oranges
- [x] DP patterns — house robber I & II, word break, palindromic substrings, decode ways
- [x] Greedy intervals — max non-overlapping, min meeting rooms, merge intervals, min arrows
- [x] Union-find patterns — count components, redundant connection, islands via DSU

## Phase 10 — Object-Oriented Programming ✅
- [x] Encapsulation — `BankAccount` private `balance_` invariant (always ≥0); negative-initial/zero-deposit throws; `ResettableCounter` demonstrates `protected` access for implementation-sharing; `override`/`final` verified via `std::is_final_v`
- [x] Inheritance — `Animal` → `Dog`/`Cat`/`LoudCat`; `describe()` as template method calling virtual `sound()`; `final` on `Dog`; virtual destructor in base; override chain verified through `Base&` → `Leaf`
- [x] Polymorphism — `Shape` pure-virtual abstract (`is_abstract_v` verified); `Circle`/`Rectangle` concrete; `PrintableCircle` multiple interface (Shape + Printable); covariant `clone()` return; `dynamic_cast<Circle*>` returns nullptr for Rectangle
- [x] RTTI — `typeid(*ptr)` gives DYNAMIC type via virtual table; `typeid(ptr)` gives STATIC type (pointer itself); `sum_circle_areas` uses dynamic_cast filter
- [x] Operator overloading — `Vector2D`: member `+=/-=/*=`; non-member `+/-/*` via friend; commutative `s*v` friend; unary `-`; `==`/`!=`; `friend operator<<`
- [x] Composition — `Car` HAS-A `Engine` (lifetime bound, not publicly accessible); `start`/`stop`/`horsepower` delegated
- [x] Multiple inheritance — `Duck : Flyable, Swimmable` (no diamond, separate bases); virtual base `DAnimal` solves diamond: `Walker` + `Swimmer2` both mark it virtual → `Mule` has ONE `DAnimal` sub-object; modifying through one slice visible via other
- [x] Thread basics — `std::thread` + `join`; `std::mutex` + `lock_guard` (RAII); `ThreadSafeCounter` proves no missed increments at 4×500; `ThreadSafeStack<T>` with `pop()` returning `nullopt` to avoid TOCTOU
- [x] Atomic & condition_variable — `fetch_add(relaxed)` for counter; CAS (`compare_exchange_weak`) loop; `SpinLock` via `atomic_flag` (acquire/release); `BoundedQueue<T>` producer/consumer: predicate-guarded `condition_variable` handles spurious wakeups
- [x] Futures & thread pool — `std::async(launch::async)` + `future.get()`; `promise/future` cross-thread communication; exceptions propagate through `future.get()`; `ThreadPool` pre-spawns workers, drains `std::function<void()>` queue via `packaged_task`, destructor sets `stop_` and `notify_all` before joining
- [x] SFINAE — `enable_if_t` to constrain overloads; `void_t` to detect members; detection idiom `is_detected_v<Op,T>`; tag dispatch selects iterator-category algorithm with zero runtime overhead
- [x] CRTP — `Comparable<D>` derives ==, !=, >, >=, <= from one `operator<`; `Countable<D>` tracks live instances per type with a `static inline` counter; `Cloneable<D>` auto-generates `virtual clone()` from the copy constructor
- [x] Type erasure — `AnyCallable<Ret(Args...)>`: concept/model pattern (internal abstract base + concrete template model + `unique_ptr`); `TypeList<Ts...>` with `TypeAt_t<N>`, `TypeContains_v<T>` compile-time type introspection

## Phase 8 — Modern C++17 features ✅
- [x] `std::variant` / `std::visit` — `overloaded{Fs...}` helper (variadic CTAD + `using Fs::operator()...`); visitor return type must be uniform across all alternatives; `get_if` for non-throwing access; mutating visit
- [x] `std::optional` / `std::string_view` / `std::any` — `parse_int` with `nullopt` on failure; `optional_chain` (monadic bind); `string_view` trim/count without allocation (verified by pointer identity); `bad_any_cast` on wrong type
- [x] `constexpr` depth & TMP — `constexpr` fib/ipow/cstrlen verified by `static_assert` (compile-time); UDLs `_B`/`_KB`/`_MB`; `FibTMP<N>` and `IPowTMP<B,E>` via `integral_constant`; `if constexpr abs_value` selects unsigned vs signed branch without dead code
- [x] **C++17 essentials** — **mandatory copy elision** (prvalue → 0 copies/moves, proven by `ElisionTracker`); NRVO ≤1 move in practice; **`noexcept`**: `safe_swap_int` verified noexcept; conditional `noexcept(std::is_nothrow_move_assignable_v<T>)`; `std::vector` moves `NoexceptMovable` (0 copies) but copies `ThrowingMovable` (>0) for the strong guarantee; **attributes** `[[nodiscard]]` on `safe_divide` and `ErrorCode`; `[[maybe_unused]]` on debug param; **`inline` variables** — `Config::MAX_CONNECTIONS` same address across the TU
- [x] **LRU Cache** — O(1) get/put with `std::list::splice` + `unordered_map` of iterators
- [x] **LFU Cache** — O(1) get/put with three hash maps and `min_freq` tracking
- [x] **Meyers' Singleton** — function-local static, thread-safe since C++11, non-copyable
- [x] **Token Bucket Rate Limiter** — deterministic (caller provides time), testable without clocks
- [x] **C++ Trivia** — RAII, rule of 5, move semantics, virtual dispatch, object slicing
- [x] **Design patterns** — Observer (`Subject<Event>`, subscribe/unsubscribe); Factory (registry + open/closed); Strategy (`std::function` swap at runtime); Builder (`QueryBuilder` fluent chaining)
