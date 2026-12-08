#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include <utility>
#include <vector>

struct MinMax {
    int min_val;
    int max_val;
};

struct KnapsackItem {
    int weight;
    int value;
};

struct MstEdge {
    int u;
    int v;
    int weight;
};

/* Divide & Conquer MinMax (refactored from D:\Practical_Files_Hammad\DAA\src\q1_minmax.cpp) */
MinMax find_min_max_dc(const std::vector<int> &arr);

/* Sorting algorithms */
void bubble_sort(std::vector<int> &arr);
void selection_sort(std::vector<int> &arr);
void quick_sort(std::vector<int> &arr);
void merge_sort(std::vector<int> &arr);

/* Searching */
int binary_search_iterative(const std::vector<int> &arr, int key);
int binary_search_recursive(const std::vector<int> &arr, int key);

/* Greedy & Graph algorithms */
double fractional_knapsack(double capacity, const std::vector<KnapsackItem> &items);
std::pair<int, std::vector<MstEdge>> prims_mst(const std::vector<std::vector<int>> &adj_matrix);
std::pair<int, std::vector<MstEdge>> kruskals_mst(int num_vertices, const std::vector<MstEdge> &edges);

#endif
