#include <cstddef>
#include <functional>
#include <iostream>
#include <optional>
#include <queue>
#include <vector>

using Graph = std::vector<std::vector<int>>;
using Order = std::vector<int>;

std::optional<Graph> readGraph(std::istream& input) {
    int n = 0;
    int m = 0;
    if (!(input >> n >> m) || n < 0 || m < 0) {
        return std::nullopt;
    }

    Graph graph(n);
    for (int i = 0; i < m; ++i) {
        int before = 0;
        int after = 0;
        input >> before >> after;
        if (!input || before < 1 || before > n || after < 1 || after > n) {
            return std::nullopt;
        }
        graph[before - 1].push_back(after - 1);
    }
    return graph;
}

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

void writeOrder(std::ostream& output, const std::optional<Order>& order) {
    if (!order) {
        output << "-1\n";
        return;
    }

    for (std::size_t i = 0; i < order->size(); ++i) {
        if (i > 0) {
            output << ' ';
        }
        output << (*order)[i] + 1;
    }
    output << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto graph = readGraph(std::cin);
    if (!graph) {
        return 1;
    }

    writeOrder(std::cout, topologicalSort(*graph));
}
