#include "topological_sort.hpp"

#include <functional>
#include <queue>

std::optional<Order> topologicalSort(const Graph& graph) {
    const int n = static_cast<int>(graph.size());

    std::vector<int> incoming(n);
    for (const auto& targets : graph) {
        for (int to : targets) {
            ++incoming[to];
        }
    }

    std::priority_queue<int, std::vector<int>, std::greater<>> ready;
    for (int v = 0; v < n; ++v) {
        if (incoming[v] == 0) {
            ready.push(v);
        }
    }

    Order order;
    while (!ready.empty()) {
        const int v = ready.top();
        ready.pop();
        order.push_back(v);

        for (int to : graph[v]) {
            if (--incoming[to] == 0) {
                ready.push(to);
            }
        }
    }

    if (static_cast<int>(order.size()) < n) {
        return std::nullopt;
    }
    return order;
}
