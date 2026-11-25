#pragma once

#include <iosfwd>
#include <string>

#include "topological_sort.hpp"

std::string formatOrder(const Order& order);
void runOrdering(std::istream& input, std::ostream& output);
