#pragma once

#include <cstddef>
#include <optional>
#include <vector>

using Order = std::vector<std::size_t>;

struct Constraint {
    std::size_t before = 0;
    std::size_t after = 0;
};

std::optional<Order> topologicalSort(std::size_t count, const std::vector<Constraint>& constraints);
