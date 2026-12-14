#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <optional>
#include <ratio>
#include <vector>

#include "ordering.hpp"
#include "topological_sort.hpp"

namespace {

using Clock = std::chrono::steady_clock;
using Duration = std::chrono::duration<double, std::micro>;
using SortFunction = std::optional<Order> (*)(const Graph&);

constexpr std::size_t RUNS = 5;
constexpr std::size_t NAIVE_LIMIT = 10000;
constexpr std::size_t PERMUTATION_LIMIT = 9;

using Timings = std::array<double, RUNS>;

std::vector<int> countIncoming(const Graph& graph) {
    std::vector<int> incoming(graph.size());
    for (const auto& targets : graph) {
        for (int to : targets) {
            ++incoming[to];
        }
    }
    return incoming;
}

std::optional<Order> naiveSort(const Graph& graph) {
    const int n = static_cast<int>(graph.size());
    std::vector<int> incoming = countIncoming(graph);
    std::vector<bool> placed(n);

    Order order;
    while (static_cast<int>(order.size()) < n) {
        int v = 0;
        while (v < n && (placed[v] || incoming[v] != 0)) {
            ++v;
        }
        if (v == n) {
            return std::nullopt;
        }

        placed[v] = true;
        order.push_back(v);
        for (int to : graph[v]) {
            --incoming[to];
        }
    }
    return order;
}

bool satisfies(const Graph& graph, const Order& order) {
    std::vector<int> position(order.size());
    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
        position[order[i]] = i;
    }
    for (int from = 0; from < static_cast<int>(graph.size()); ++from) {
        for (int to : graph[from]) {
            if (position[from] >= position[to]) {
                return false;
            }
        }
    }
    return true;
}

std::optional<Order> permutationSort(const Graph& graph) {
    Order order(graph.size());
    std::iota(order.begin(), order.end(), 0);
    do {
        if (satisfies(graph, order)) {
            return order;
        }
    } while (std::ranges::next_permutation(order).found);
    return std::nullopt;
}

double median(Timings timings) {
    std::ranges::sort(timings);
    return timings[RUNS / 2];
}

std::optional<Order> measure(const char* name, SortFunction sort, const Graph& graph) {
    Timings times{};
    std::optional<Order> result;
    for (double& time : times) {
        const auto start = Clock::now();
        result = sort(graph);
        time = Duration(Clock::now() - start).count();
    }
    std::cout << name << " time: " << median(times) << "us\n";
    return result;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(1);

    const auto graph = readGraph(std::cin);
    if (!graph) {
        return 1;
    }

    const auto order = measure("Heap greedy", topologicalSort, *graph);
    std::cout << "Order found: " << (order ? "yes" : "no") << '\n';

    if (graph->size() > NAIVE_LIMIT) {
        std::cout << "Naive greedy skipped: input is too large\n";
        return 0;
    }

    bool equal = measure("Naive greedy", naiveSort, *graph) == order;
    if (graph->size() <= PERMUTATION_LIMIT) {
        equal = equal && measure("Permutations", permutationSort, *graph) == order;
    }
    std::cout << "Results equal: " << (equal ? "yes" : "no") << '\n';
    return equal ? 0 : 1;
}
