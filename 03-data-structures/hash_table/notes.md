# Hash Table (separate chaining)

A **hash map** stores key/value pairs in an array of **buckets**. A hash function maps a
key to a bucket index; collisions (different keys, same index) are handled by **separate
chaining** — each bucket holds a small list of entries. See [HashMap.hpp](HashMap.hpp).

## Load factor & rehashing
`load_factor = size / bucket_count`. When it exceeds `0.75`, the table doubles its bucket
count and **rehashes** every entry. This keeps chains short so operations stay O(1) on
average. Rehashing is O(n) but happens rarely, so `insert` is **amortized O(1)**.

## Complexity
| Operation | Average | Worst | Worst cause                    |
|-----------|---------|-------|--------------------------------|
| `insert`  | O(1)    | O(n)  | all keys collide / rehash      |
| `find`    | O(1)    | O(n)  | one long chain                 |
| `erase`   | O(1)    | O(n)  | one long chain                 |

A good hash function spreads keys uniformly; a bad one degrades every operation to O(n).

## Design notes
- **Separate chaining** (used here) vs **open addressing** (linear/quadratic probing,
  double hashing) — the other major collision strategy. Open addressing is more
  cache-friendly but needs tombstones for deletion and careful load management.
- `erase` uses **swap-and-pop** within a bucket: O(1) removal since order in a bucket
  doesn't matter.
- References returned by `insert`/`operator[]` are invalidated by a later rehash.

## Interview talking points
- Design `unordered_map`; explain average vs worst case and when it degrades.
- Two Sum, group anagrams, subarray-sum-equals-k — canonical hashing problems.
- Build an **LRU cache** (hash map + doubly linked list).
- Why hashing gives O(1) average but can't guarantee O(1) worst case.

## Self-check
- [ ] I can implement separate chaining with rehashing from memory.
- [ ] I can explain load factor and amortized O(1) insert.
- [ ] I can contrast chaining with open addressing.
- [ ] I can build an LRU cache.
