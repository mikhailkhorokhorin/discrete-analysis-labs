#pragma once

#include <optional>
#include <vector>

using Graph = std::vector<std::vector<int>>;
using Order = std::vector<int>;

std::optional<Order> topologicalSort(const Graph& graph);
