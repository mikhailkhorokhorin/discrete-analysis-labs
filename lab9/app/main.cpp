#include <iostream>

#include "paths.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto problem = readProblem(std::cin);
    if (!problem) {
        return 1;
    }

    writeDistance(std::cout, bellmanFord(problem->graph, problem->start, problem->finish));
}
