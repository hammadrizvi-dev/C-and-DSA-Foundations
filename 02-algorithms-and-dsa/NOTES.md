# Design & Analysis of Algorithms Notes

Summary notes covering classic searching, sorting, greedy, and graph MST algorithms from MDU B.Tech DAA practicals, refactored into reusable header and library functions with unit tests.

## Complexity Summary

| Algorithm | Best | Average | Worst | Extra Space |
|---|---|---|---|---|
| Binary Search | `O(1)` | `O(log n)` | `O(log n)` | `O(1)` iterative / `O(log n)` rec |
| Bubble Sort | `O(n)` (early exit) | `O(n^2)` | `O(n^2)` | `O(1)` |
| Selection Sort | `O(n^2)` | `O(n^2)` | `O(n^2)` | `O(1)` |
| Quick Sort | `O(n log n)` | `O(n log n)` | `O(n^2)` | `O(log n)` stack |
| Merge Sort | `O(n log n)` | `O(n log n)` | `O(n log n)` | `O(n)` |
| Fractional Knapsack | - | `O(k log k)` | `O(k log k)` | `O(k)` |
| Prim's / Kruskal's MST | - | `O(V^2)` / `O(E log E)` | `O(V^2)` / `O(E log E)` | `O(V)` |

## Notes on Refactors

- Middle-element pivot selection inside `partition` avoids worst-case quadratic behavior on already-sorted arrays.
- Kruskal's MST uses Union-Find with path compression + union by rank (`O(alpha(V))` amortized find/union).
