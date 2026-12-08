#include "../include/c_basics.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

unsigned long long factorial_iter(unsigned int n) {
    unsigned long long res = 1ULL;
    for (unsigned int i = 2; i <= n; ++i) {
        res *= i;
    }
    return res;
}

unsigned long long factorial_rec(unsigned int n) {
    if (n <= 1U) {
        return 1ULL;
    }
    return n * factorial_rec(n - 1U);
}

int gcd_euclid(int a, int b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        int rem = a % b;
        a = b;
        b = rem;
    }
    return a;
}

int is_prime(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int d = 3; d * d <= n; d += 2) {
        if (n % d == 0) return 0;
    }
    return 1;
}

void swap_ints(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void reverse_array_ptr(int *arr, size_t n) {
    if (!arr || n < 2) return;
    int *left = arr;
    int *right = arr + (n - 1);
    while (left < right) {
        swap_ints(left, right);
        ++left;
        --right;
    }
}

int find_min_max_ptr(const int *arr, size_t n, int *out_min, int *out_max) {
    if (!arr || n == 0 || !out_min || !out_max) return -1;
    int mn = *arr;
    int mx = *arr;
    for (size_t i = 1; i < n; ++i) {
        int val = *(arr + i);
        if (val < mn) mn = val;
        if (val > mx) mx = val;
    }
    *out_min = mn;
    *out_max = mx;
    return 0;
}

size_t str_length_ptr(const char *s) {
    if (!s) return 0;
    const char *p = s;
    while (*p != '\0') {
        ++p;
    }
    return (size_t)(p - s);
}

int is_palindrome_ci(const char *s) {
    if (!s) return 0;
    size_t len = str_length_ptr(s);
    if (len == 0) return 1;
    const char *l = s;
    const char *r = s + (len - 1);
    while (l < r) {
        while (l < r && !isalnum((unsigned char)*l)) ++l;
        while (l < r && !isalnum((unsigned char)*r)) --r;
        if (tolower((unsigned char)*l) != tolower((unsigned char)*r)) return 0;
        ++l;
        --r;
    }
    return 1;
}

int vec_init(IntVector *v, size_t initial_capacity) {
    if (!v || initial_capacity == 0) return -1;
    v->data = (int *)malloc(initial_capacity * sizeof(int));
    if (!v->data) return -1;
    v->size = 0;
    v->capacity = initial_capacity;
    return 0;
}

int vec_push(IntVector *v, int value) {
    if (!v) return -1;
    if (v->size == v->capacity) {
        size_t next_cap = v->capacity * 2;
        int *resized = (int *)realloc(v->data, next_cap * sizeof(int));
        if (!resized) return -1;
        v->data = resized;
        v->capacity = next_cap;
    }
    v->data[v->size++] = value;
    return 0;
}

void vec_free(IntVector *v) {
    if (!v) return;
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int write_text_lines(const char *path, const char *const *lines, size_t count) {
    FILE *fp = fopen(path, "w");
    if (!fp) return -1;
    for (size_t i = 0; i < count; ++i) {
        if (fprintf(fp, "%s\n", lines[i]) < 0) {
            fclose(fp);
            return -1;
        }
    }
    fclose(fp);
    return 0;
}

int count_text_lines(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) return -1;
    int ch;
    int lines = 0;
    int prev = '\n';
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') ++lines;
        prev = ch;
    }
    if (prev != '\n') ++lines;
    fclose(fp);
    return lines;
}
