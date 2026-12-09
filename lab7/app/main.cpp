#include <iostream>

#include "traversal.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto result = findMinPath(readMatrix(std::cin));
    if (result.columns.empty()) {
        return 1;
    }
    writePath(std::cout, result);
}
