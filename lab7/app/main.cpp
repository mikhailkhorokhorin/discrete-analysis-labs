#include <iostream>

#include "traversal.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const Matrix matrix = readMatrix(std::cin);
    if (matrix.empty()) {
        return 1;
    }

    writePath(std::cout, findMinPath(matrix));
}
