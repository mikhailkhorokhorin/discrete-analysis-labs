#pragma once

#include <optional>
#include <vector>

struct Edge {
    int to = 0;
    int weight = 0;
};

using Graph = std::vector<std::vector<Edge>>;

std::optional<long long> bellmanFord(const Graph& graph, int start, int finish);
