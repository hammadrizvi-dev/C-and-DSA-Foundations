#include "../include/c_basics.h"

#include <assert.h>
#include <stdio.h>

int main(void) {
    /* 1. Loops, math & recursion */
    assert(factorial_iter(0) == 1ULL);
    assert(factorial_iter(10) == 3628800ULL);
    assert(factorial_rec(10) == 3628800ULL);
    assert(gcd_euclid(48, 18) == 6);
    assert(gcd_euclid(-24, 16) == 8);
    assert(is_prime(2) == 1);
    assert(is_prime(29) == 1);
    assert(is_prime(1) == 0);
    assert(is_prime(21) == 0);

    /* 2. Pointers & arrays */
    int x = 10, y = 25;
    swap_ints(&x, &y);
    assert(x == 25 && y == 10);

    int arr[] = {1, 2, 3, 4, 5};
    reverse_array_ptr(arr, 5);
    assert(arr[0] == 5 && arr[2] == 3 && arr[4] == 1);

    int mn = 0, mx = 0;
    assert(find_min_max_ptr(arr, 5, &mn, &mx) == 0);
    assert(mn == 1 && mx == 5);
    assert(find_min_max_ptr(NULL, 0, &mn, &mx) == -1);

    /* 3. Pointer strings & palindrome check */
    assert(str_length_ptr("Hammad") == 6);
    assert(str_length_ptr("") == 0);
    assert(is_palindrome_ci("A man, a plan, a canal: Panama") == 1);
    assert(is_palindrome_ci("hello") == 0);

    /* 4. Dynamic array (malloc / realloc / free) */
    IntVector vec;
    assert(vec_init(&vec, 2) == 0);
    for (int i = 1; i <= 6; ++i) {
        assert(vec_push(&vec, i * 10) == 0);
    }
    assert(vec.size == 6);
    assert(vec.capacity >= 6);
    assert(vec.data[5] == 60);
    vec_free(&vec);
    assert(vec.data == NULL);

    /* 5. File I/O */
    const char *sample_path = "tmp_c_test_notes.txt";
    const char *rows[] = {"line one", "line two", "line three"};
    assert(write_text_lines(sample_path, rows, 3) == 0);
    assert(count_text_lines(sample_path) == 3);
    remove(sample_path);

    printf("All C11 fundamentals tests passed cleanly.\n");
    return 0;
}
