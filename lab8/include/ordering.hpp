#pragma once

#include <iosfwd>
#include <optional>

#include "topological_sort.hpp"

std::optional<Graph> readGraph(std::istream& input);
void writeOrder(std::ostream& output, const std::optional<Order>& order);
