#include "../include/algorithms.hpp"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <iostream>
#include <random>
#include <vector>

static void print_benchmark() {
    std::mt19937 rng(42);
    const std::vector<int> sizes = {1000, 3000, 6000};
    for (int n : sizes) {
        std::vector<int> base(n);
        for (int i = 0; i < n; ++i) {
            base[i] = static_cast<int>(rng() % 100000);
        }
        auto bench = [&](auto fn) -> double {
            std::vector<int> copy = base;
            auto t0 = std::chrono::steady_clock::now();
            fn(copy);
            auto t1 = std::chrono::steady_clock::now();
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

int main(int argc, char **argv) {
    if (argc > 1 && std::strcmp(argv[1], "--bench") == 0) {
        print_benchmark();
        return 0;
    }

    std::cout << "=== DAA Algorithms Demo ===\n";
    std::vector<int> sample = {34, 11, 87, 2, 55, 19};
    MinMax mm = find_min_max_dc(sample);
    std::cout << "Divide & Conquer MinMax: min=" << mm.min_val << ", max=" << mm.max_val << "\n";

    std::vector<int> sorted = sample;
    merge_sort(sorted);
    std::cout << "Merge sorted:";
    for (int x : sorted) std::cout << " " << x;
    std::cout << "\nIndex of 55 (binary search): " << binary_search_iterative(sorted, 55) << "\n";

    std::vector<KnapsackItem> items = {{10, 60}, {20, 100}, {30, 120}};
    std::cout << "Fractional Knapsack (cap=50): " << fractional_knapsack(50.0, items) << "\n";

    std::vector<MstEdge> edges = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    auto mst = kruskals_mst(4, edges);
    std::cout << "Kruskal MST weight: " << mst.first << " (" << mst.second.size() << " edges)\n";
    return 0;
}
