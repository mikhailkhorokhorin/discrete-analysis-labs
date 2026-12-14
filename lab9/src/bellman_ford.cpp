#include "bellman_ford.hpp"

#include <cstddef>
#include <limits>
#include <queue>

std::optional<long long> bellmanFord(const Graph& graph, int start, int finish) {
    const int n = static_cast<int>(graph.size());
    const long long infinity = std::numeric_limits<long long>::max();

    std::vector<long long> distance(n, infinity);
    std::vector<bool> queued(n);
    std::queue<int> changed;

    distance[start] = 0;
    changed.push(start);
    queued[start] = true;

    for (int pass = 1; pass < n && !changed.empty(); ++pass) {
        for (std::size_t count = changed.size(); count > 0; --count) {
            const int from = changed.front();
            changed.pop();
            queued[from] = false;

            for (const auto& [to, weight] : graph[from]) {
                if (distance[from] + weight < distance[to]) {
                    distance[to] = distance[from] + weight;
                    if (!queued[to]) {
                        changed.push(to);
                        queued[to] = true;
                    }
                }
            }
        }
    }

    if (distance[finish] == infinity) {
        return std::nullopt;
    }
    return distance[finish];
}
