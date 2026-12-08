#include "../include/algorithms.hpp"

#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace {

MinMax min_max_helper(const std::vector<int> &arr, int low, int high) {
    if (low == high) {
        return {arr[low], arr[low]};
    }
    if (high == low + 1) {
        return (arr[low] < arr[high]) ? MinMax{arr[low], arr[high]} : MinMax{arr[high], arr[low]};
    }
    int mid = low + (high - low) / 2;
    MinMax left = min_max_helper(arr, low, mid);
    MinMax right = min_max_helper(arr, mid + 1, high);
    return {std::min(left.min_val, right.min_val), std::max(left.max_val, right.max_val)};
}

int partition(std::vector<int> &arr, int low, int high) {
    /* Use middle-element pivot to avoid O(n^2) worst case on already-sorted input */
    int mid = low + (high - low) / 2;
    std::swap(arr[mid], arr[high]);
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] < pivot) {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quick_sort_impl(std::vector<int> &arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_impl(arr, low, pi - 1);
        quick_sort_impl(arr, pi + 1, high);
    }
}

void merge_ranges(std::vector<int> &arr, int left, int mid, int right) {
    std::vector<int> lhs(arr.begin() + left, arr.begin() + mid + 1);
    std::vector<int> rhs(arr.begin() + mid + 1, arr.begin() + right + 1);
    size_t i = 0, j = 0;
    int k = left;
    while (i < lhs.size() && j < rhs.size()) {
        if (lhs[i] <= rhs[j]) {
            arr[k++] = lhs[i++];
        } else {
            arr[k++] = rhs[j++];
        }
    }
    while (i < lhs.size()) arr[k++] = lhs[i++];
    while (j < rhs.size()) arr[k++] = rhs[j++];
}

void merge_sort_impl(std::vector<int> &arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_impl(arr, left, mid);
        merge_sort_impl(arr, mid + 1, right);
        merge_ranges(arr, left, mid, right);
    }
}

int binary_rec_impl(const std::vector<int> &arr, int low, int high, int key) {
    if (low > high) return -1;
    int mid = low + (high - low) / 2;
    if (arr[mid] == key) return mid;
    if (arr[mid] < key) return binary_rec_impl(arr, mid + 1, high, key);
    return binary_rec_impl(arr, low, mid - 1, key);
}

int dsu_find(std::vector<int> &parent, int x) {
    if (parent[x] != x) {
        parent[x] = dsu_find(parent, parent[x]);
    }
    return parent[x];
}

}  // namespace

MinMax find_min_max_dc(const std::vector<int> &arr) {
    if (arr.empty()) {
        throw std::invalid_argument("Input array must not be empty");
    }
    return min_max_helper(arr, 0, static_cast<int>(arr.size()) - 1);
}

void bubble_sort(std::vector<int> &arr) {
    const size_t n = arr.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        bool swapped = false;
        for (size_t j = 0; j + 1 < n - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selection_sort(std::vector<int> &arr) {
    const size_t n = arr.size();
    for (size_t i = 0; i + 1 < n; ++i) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        std::swap(arr[i], arr[min_idx]);
    }
}

void quick_sort(std::vector<int> &arr) {
    if (arr.size() > 1) {
        quick_sort_impl(arr, 0, static_cast<int>(arr.size()) - 1);
    }
}

void merge_sort(std::vector<int> &arr) {
    if (arr.size() > 1) {
        merge_sort_impl(arr, 0, static_cast<int>(arr.size()) - 1);
    }
}

int binary_search_iterative(const std::vector<int> &arr, int key) {
    int low = 0;
    int high = static_cast<int>(arr.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) return mid;
        if (arr[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int binary_search_recursive(const std::vector<int> &arr, int key) {
    if (arr.empty()) return -1;
    return binary_rec_impl(arr, 0, static_cast<int>(arr.size()) - 1, key);
}

double fractional_knapsack(double capacity, const std::vector<KnapsackItem> &items) {
    if (capacity < 0.0) {
        throw std::invalid_argument("Capacity must be non-negative");
    }
    std::vector<KnapsackItem> sorted = items;
    std::sort(sorted.begin(), sorted.end(), [](const KnapsackItem &a, const KnapsackItem &b) {
        double ra = (a.weight > 0) ? static_cast<double>(a.value) / a.weight : 0.0;
        double rb = (b.weight > 0) ? static_cast<double>(b.value) / b.weight : 0.0;
        return ra > rb;
    });

    double total_value = 0.0;
    double rem = capacity;
    for (const auto &it : sorted) {
        if (it.weight <= 0 || rem <= 0.0) continue;
        if (rem >= it.weight) {
            rem -= it.weight;
            total_value += it.value;
        } else {
            total_value += (static_cast<double>(it.value) / it.weight) * rem;
            break;
        }
    }
    return total_value;
}

std::pair<int, std::vector<MstEdge>> prims_mst(const std::vector<std::vector<int>> &adj_matrix) {
    const int n = static_cast<int>(adj_matrix.size());
    if (n <= 1) return {0, {}};
    const int INF = std::numeric_limits<int>::max();

    std::vector<bool> visited(n, false);
    visited[0] = true;
    int total_cost = 0;
    std::vector<MstEdge> mst;

    for (int step = 0; step < n - 1; ++step) {
        int best_w = INF;
        int best_u = -1, best_v = -1;
        for (int u = 0; u < n; ++u) {
            if (!visited[u]) continue;
            for (int v = 0; v < n; ++v) {
                int w = adj_matrix[u][v];
                if (!visited[v] && w > 0 && w < best_w) {
                    best_w = w;
                    best_u = u;
                    best_v = v;
                }
            }
        }
        if (best_v == -1) {
            throw std::runtime_error("Graph is disconnected; MST does not span all vertices");
        }
        visited[best_v] = true;
        total_cost += best_w;
        mst.push_back({best_u, best_v, best_w});
    }
    return {total_cost, mst};
}

std::pair<int, std::vector<MstEdge>> kruskals_mst(int num_vertices, const std::vector<MstEdge> &edges) {
    if (num_vertices <= 1) return {0, {}};
    std::vector<MstEdge> sorted = edges;
    std::sort(sorted.begin(), sorted.end(), [](const MstEdge &a, const MstEdge &b) {
        return a.weight < b.weight;
    });

    std::vector<int> parent(num_vertices);
    std::iota(parent.begin(), parent.end(), 0);
    std::vector<int> rank(num_vertices, 0);

    int total_cost = 0;
    std::vector<MstEdge> mst;

    for (const auto &e : sorted) {
        int ru = dsu_find(parent, e.u);
        int rv = dsu_find(parent, e.v);
        if (ru != rv) {
            if (rank[ru] < rank[rv]) std::swap(ru, rv);
            parent[rv] = ru;
            if (rank[ru] == rank[rv]) ++rank[ru];
            mst.push_back(e);
            total_cost += e.weight;
            if (static_cast<int>(mst.size()) == num_vertices - 1) break;
        }
    }
    if (static_cast<int>(mst.size()) != num_vertices - 1) {
        throw std::runtime_error("Graph is disconnected; Kruskal MST incomplete");
    }
    return {total_cost, mst};
}
