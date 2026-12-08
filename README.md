# C and DSA Foundations

Clean C11 fundamentals and C++17 Design and Analysis of Algorithms (DAA) implementations from studying C programming (Saurabh Shukla / MySirG playlist) alongside MDU B.Tech Computer Science and Engineering labs.

## What Is Inside

| Module | Topics Covered | Entry Files |
|---|---|---|
| `01-c-fundamentals` | Recursion, Euclid GCD, primes, pointers, arrays, C strings, `IntVector` (`malloc` / `realloc` / `free`), file I/O | [`c_basics.h`](01-c-fundamentals/include/c_basics.h), [`basics_demo.c`](01-c-fundamentals/examples/basics_demo.c), [`NOTES.md`](01-c-fundamentals/NOTES.md) |
| `02-algorithms-and-dsa` | Divide-and-conquer MinMax, Bubble/Selection/Quick/Merge Sort, Binary Search, Fractional Knapsack, Prim's and Kruskal's MST | [`algorithms.hpp`](02-algorithms-and-dsa/include/algorithms.hpp), [`daa_demo.cpp`](02-algorithms-and-dsa/cli/daa_demo.cpp), [`NOTES.md`](02-algorithms-and-dsa/NOTES.md) |

## Memory Model (C Stack vs Heap)

```mermaid
flowchart LR
    S["Stack Frame (Local Vars)"] -->|"stores pointer address"| H["Heap Block (malloc / realloc)"]
    V["IntVector { data, size, capacity }"] -->|"grows 2x when size == capacity"| H
    H -->|"vec_free() calls free(data)"| F["Released cleanly (ptr = NULL)"]
```

## Algorithm Complexity Flow

```mermaid
flowchart TD
    A["Input Array / Graph"] --> B{"Problem Type"}
    B -->|"Search Sorted"| S["Binary Search: O(log n)"]
    B -->|"Sort Array"| SO["Bubble / Selection: O(n^2) vs Quick / Merge: O(n log n)"]
    B -->|"Weighted Graph MST"| G["Prim O(V^2) / Kruskal + Union-Find O(E log E)"]
    B -->|"Fractional Knapsack"| K["Greedy value/weight ratio: O(k log k)"]
```

<p align="center">
  <img src="docs/assets/sorting-benchmark.png" alt="C++17 sorting runtime comparison from Ubuntu CI" width="760">
</p>

## Build and Run Tests

Every push runs strict `-Wall -Wextra -Werror` C11 and C++17 checks via [`.github/workflows/c-dsa-ci.yml`](.github/workflows/c-dsa-ci.yml).

```bash
# C11 unit tests and walkthrough
gcc -std=c11 -Wall -Wextra -Werror -I01-c-fundamentals/include \
  01-c-fundamentals/src/c_basics.c \
  01-c-fundamentals/tests/test_c_fundamentals.c -o build/test_c
./build/test_c

# C++17 DAA tests and CLI demo
g++ -std=c++17 -Wall -Wextra -Werror -O2 -I02-algorithms-and-dsa/include \
  02-algorithms-and-dsa/src/algorithms.cpp \
  02-algorithms-and-dsa/tests/test_algorithms.cpp -o build/test_cpp
./build/test_cpp
```

## Author

Built and maintained by **Hammad Rizvi** ([hammadrizvi.tech](https://hammadrizvi.tech/) | [Hammadrizvi346@gmail.com](mailto:Hammadrizvi346@gmail.com)).
