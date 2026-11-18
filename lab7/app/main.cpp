#include <iostream>
#include <utility>

#include "traversal.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    auto matrix = readMatrix(std::cin);
    if (matrix.empty()) {
        return 1;
    }

    const auto result = findMinPath(std::move(matrix));
    if (result.columns.empty()) {
        return 1;
    }
    writePath(std::cout, result);
}
