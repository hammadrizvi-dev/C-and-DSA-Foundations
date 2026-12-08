# C Fundamentals Notes (Pointer, Memory, and Recursion Basics)

Summary notes from studying C programming (Saurabh Shukla / MySirG playlist) alongside college DSA labs.

## Why Pointers Matter in C

- Every normal variable stores a **value** (`x = 10`). A pointer stores a **memory address** (`int *p = &x`).
- Passing `&x` into functions (`swap_ints(&x, &y)`) lets a function modify the caller's variable directly without copying large arrays.
- Arrays decay to a pointer to element `0`, so `*(arr + i)` steps forward by `sizeof(int)` bytes on every increment.

## Stack vs Heap Memory

- Local arrays like `int arr[10];` live on the **stack** and vanish when the function returns.
- `malloc(n * sizeof(int))` and `realloc(...)` allocate dynamically on the **heap** so buffers can grow at runtime (`IntVector` doubles capacity when full).
- Always pair every `malloc` with `free(ptr)` and set `ptr = NULL` to prevent leaks or dangling pointers.

## Iterative vs Recursive Calls

- `factorial_iter` runs in a single loop with `O(1)` stack space.
- `factorial_rec` stays short to write, though each recursive call allocates a new stack frame (`O(n)` depth).
