#include "../include/algorithms.hpp"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <cmath>
#include <iostream>
#include <random>
#include <vector>

static void run_sorting_benchmark() {
    std::mt19937 rng(42);
    const std::vector<int> sizes = {1000, 3000, 6000};
    for (int n : sizes) {
        std::vector<int> base(n);
        for (int i = 0; i < n; ++i) base[i] = static_cast<int>(rng() % 100000);

        auto bench = [&](auto fn) -> double {
            std::vector<int> copy = base;
            auto t0 = std::chrono::steady_clock::now();
            fn(copy);
            auto t1 = std::chrono::steady_clock::now();
            assert(std::is_sorted(copy.begin(), copy.end()));
            return std::chrono::duration<double, std::milli>(t1 - t0).count();
        };

        double b_ms = bench([](std::vector<int> &v) { bubble_sort(v); });
        double s_ms = bench([](std::vector<int> &v) { selection_sort(v); });
        double q_ms = bench([](std::vector<int> &v) { quick_sort(v); });
        double m_ms = bench([](std::vector<int> &v) { merge_sort(v); });
        std::cout << "BENCH n=" << n
                  << " bubble=" << b_ms << "ms"
                  << " selection=" << s_ms << "ms"
                  << " quick=" << q_ms << "ms"
                  << " merge=" << m_ms << "ms\n";
    }
}

int main() {
    /* 1. Divide & Conquer MinMax */
    std::vector<int> arr = {12, 45, 7, 23, 56, 89, 3, 19};
    MinMax mm = find_min_max_dc(arr);
    assert(mm.min_val == 3 && mm.max_val == 89);

    MinMax single = find_min_max_dc({42});
    assert(single.min_val == 42 && single.max_val == 42);

    /* 2. All 4 sorting algorithms agree on unsorted + duplicates + negatives */
    std::vector<int> base = {5, -3, 12, 5, 0, 99, -10, 1};
    std::vector<int> expected = {-10, -3, 0, 1, 5, 5, 12, 99};

    auto v1 = base; bubble_sort(v1); assert(v1 == expected);
    auto v2 = base; selection_sort(v2); assert(v2 == expected);
    auto v3 = base; quick_sort(v3); assert(v3 == expected);
    auto v4 = base; merge_sort(v4); assert(v4 == expected);

    /* 3. Binary search (iterative & recursive) */
    assert(binary_search_iterative(expected, 5) != -1);
    assert(binary_search_iterative(expected, -10) == 0);
    assert(binary_search_iterative(expected, 99) == 7);
    assert(binary_search_iterative(expected, 42) == -1);
    assert(binary_search_recursive(expected, 1) == 3);
    assert(binary_search_recursive(expected, 42) == -1);

    /* 4. Fractional Knapsack */
    std::vector<KnapsackItem> items = {{10, 60}, {20, 100}, {30, 120}};
    double max_val = fractional_knapsack(50.0, items);
    assert(std::abs(max_val - 240.0) < 1e-6);

    /* 5. Prim's & Kruskal's MST agree on minimum spanning tree weight = 16 */
    std::vector<std::vector<int>> adj = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0},
    };
    auto prim = prims_mst(adj);
    assert(prim.first == 16);
    assert(prim.second.size() == 4);

    std::vector<MstEdge> edges = {
        {0, 1, 2}, {0, 3, 6}, {1, 2, 3}, {1, 3, 8},
        {1, 4, 5}, {2, 4, 7}, {3, 4, 9},
    };
    auto kruskal = kruskals_mst(5, edges);
    assert(kruskal.first == 16);
    assert(kruskal.second.size() == 4);

    std::cout << "All C++17 DAA algorithm tests passed cleanly.\n";
    run_sorting_benchmark();
    return 0;
}
