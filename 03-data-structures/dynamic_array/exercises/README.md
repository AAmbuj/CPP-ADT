# Exercises — Dynamic Array

Implement each in a copy of [DynamicArray.hpp](DynamicArray.hpp) and add tests mirroring
[tests/dynamic_array_test.cpp](tests/dynamic_array_test.cpp). Run with:

```bash
bazel test //03-data-structures/dynamic_array:dynamic_array_test
```

## Build-the-structure
1. **`insert(index, value)`** — insert at an arbitrary index, shifting elements right. O(n).
2. **`erase(index)`** — remove at an index, shifting elements left. O(n).
3. **`shrink_to_fit()`** — reallocate so `capacity == size`.
4. **`resize(n, value)`** — grow (append copies of `value`) or shrink (destroy tail).
5. **`operator==`** — element-wise equality between two arrays.

## Use-the-structure (classic interview problems)
6. **Remove Duplicates from Sorted Array** — in place, return new length.
7. **Move Zeroes** — push all zeros to the end, keep relative order, in place.
8. **Rotate Array** by `k` steps in O(n) time and O(1) extra space (reversal trick).
9. **Merge Sorted Array** — merge B into A in place from the back.
10. **Maximum Subarray** (Kadane's algorithm) — O(n).

## Stretch
- Make the growth factor configurable and measure reallocation counts.
- Add a `const_iterator` type and `cbegin()/cend()`.
- Provide the **strong exception guarantee** for `insert` even when `T`'s copy throws.
