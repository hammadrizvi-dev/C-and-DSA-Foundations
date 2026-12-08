#include "../include/c_basics.h"

#include <stdio.h>

int main(void) {
    printf("=== C Fundamentals Walkthrough ===\n");
    printf("5! (iter) = %llu, 5! (rec) = %llu\n", factorial_iter(5), factorial_rec(5));
    printf("gcd(48, 18) = %d, is_prime(29) = %d\n", gcd_euclid(48, 18), is_prime(29));

    int nums[] = {14, 3, 27, 9, 42};
    size_t n = sizeof(nums) / sizeof(nums[0]);
    int mn = 0, mx = 0;
    find_min_max_ptr(nums, n, &mn, &mx);
    printf("Array min=%d, max=%d\n", mn, mx);

    reverse_array_ptr(nums, n);
    printf("Reversed: ");
    for (size_t i = 0; i < n; ++i) {
        printf("%d%s", nums[i], (i + 1 < n) ? " " : "\n");
    }

    printf("str_length_ptr(\"Hammad\") = %zu\n", str_length_ptr("Hammad"));
    printf("is_palindrome_ci(\"Madam\") = %d\n", is_palindrome_ci("Madam"));

    IntVector vec;
    if (vec_init(&vec, 2) == 0) {
        for (int val = 10; val <= 50; val += 10) {
            vec_push(&vec, val);
        }
        printf("Dynamic IntVector size=%zu, capacity=%zu\n", vec.size, vec.capacity);
        vec_free(&vec);
    }
    return 0;
}
