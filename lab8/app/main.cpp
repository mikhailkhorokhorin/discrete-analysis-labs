#include <iostream>

#include "ordering.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto graph = readGraph(std::cin);
    if (!graph) {
        return 1;
    }

    writeOrder(std::cout, topologicalSort(*graph));
}
