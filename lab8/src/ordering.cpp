#include "ordering.hpp"

#include <cstddef>
#include <istream>
#include <ostream>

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
