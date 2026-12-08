#ifndef C_BASICS_H
#define C_BASICS_H

#include <stddef.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} IntVector;

/* Math & recursion */
unsigned long long factorial_iter(unsigned int n);
unsigned long long factorial_rec(unsigned int n);
int gcd_euclid(int a, int b);
int is_prime(int n);

/* Pointers, arrays & strings */
void swap_ints(int *a, int *b);
void reverse_array_ptr(int *arr, size_t n);
int find_min_max_ptr(const int *arr, size_t n, int *out_min, int *out_max);
size_t str_length_ptr(const char *s);
int is_palindrome_ci(const char *s);

/* Dynamic memory (malloc / realloc / free) */
int vec_init(IntVector *v, size_t initial_capacity);
int vec_push(IntVector *v, int value);
void vec_free(IntVector *v);

/* File handling */
int write_text_lines(const char *path, const char *const *lines, size_t count);
int count_text_lines(const char *path);

#endif
