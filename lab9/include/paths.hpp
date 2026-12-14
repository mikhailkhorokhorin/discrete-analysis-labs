#pragma once

#include <iosfwd>
#include <optional>

#include "bellman_ford.hpp"

struct Problem {
    Graph graph;
    int start = 0;
    int finish = 0;
};

std::optional<Problem> readProblem(std::istream& input);
void writeDistance(std::ostream& output, std::optional<long long> distance);
