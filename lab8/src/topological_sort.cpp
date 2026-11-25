#include "topological_sort.hpp"

#include <cstddef>
#include <functional>
#include <optional>
#include <queue>
#include <vector>

std::optional<Order> topologicalSort(std::size_t count,
                                     const std::vector<Constraint>& constraints) {
    std::vector<std::vector<std::size_t>> next(count + 1);
    std::vector<std::size_t> indegree(count + 1, 0);
    for (const Constraint& constraint : constraints) {
        next[constraint.before].push_back(constraint.after);
        ++indegree[constraint.after];
    }

    std::priority_queue<std::size_t, std::vector<std::size_t>, std::greater<>> ready;
    for (std::size_t object = 1; object <= count; ++object) {
        if (indegree[object] == 0) {
            ready.push(object);
        }
    }

    Order order;
    order.reserve(count);
    while (!ready.empty()) {
        const std::size_t object = ready.top();
        ready.pop();
        order.push_back(object);
        for (const std::size_t target : next[object]) {
            if (--indegree[target] == 0) {
                ready.push(target);
            }
        }
    }
    if (order.size() != count) {
        return std::nullopt;
    }
    return order;
}
