# Sorting

Reference implementations of the three sorts you must be able to write and analyze in an
interview. See [sorting.hpp](sorting.hpp). Each takes a `std::vector<T>` and an optional
comparator (default `std::less<T>`).

## The algorithms
| Algorithm        | Best      | Average    | Worst      | Space   | Stable | In place |
|------------------|-----------|------------|------------|---------|--------|----------|
| Insertion sort   | O(n)      | O(n^2)     | O(n^2)     | O(1)    | Yes    | Yes      |
| Merge sort       | O(n log n)| O(n log n) | O(n log n) | O(n)    | Yes    | No       |
| Quick sort       | O(n log n)| O(n log n) | O(n^2)     | O(log n)| No     | Yes      |

- **Insertion sort** shines on small or nearly-sorted arrays (used as the base case in
  hybrid sorts like introsort/timsort).
- **Merge sort** is stable and has guaranteed `O(n log n)`; the natural choice for linked
  lists and external sorting.
- **Quick sort** here uses a **randomized pivot** to make the `O(n^2)` worst case
  astronomically unlikely, and recurses into the smaller partition to bound stack depth
  to `O(log n)`.

## Interview talking points
- Derive the recurrence `T(n) = 2T(n/2) + O(n)` and solve it with the master theorem.
- Why comparison sorts cannot beat `Ω(n log n)`; when to use **counting/radix/bucket**.
- What **stability** means and when it matters (multi-key sorts).
- Quick sort pivot strategies: last element, random, median-of-three, and introsort's
  fallback to heap sort.

## Self-check
- [ ] I can implement merge and quick sort from memory.
- [ ] I can explain the space and stability trade-offs of each.
- [ ] I know why quicksort degrades and how randomization fixes it.
- [ ] I can name a stable `O(n)` sort and its assumptions.
