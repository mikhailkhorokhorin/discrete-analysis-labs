#include "traversal.hpp"

#include <cstddef>
#include <istream>
#include <ostream>

Matrix readMatrix(std::istream& input) {
    int n = 0;
    int m = 0;
    input >> n >> m;
    if (n < 1 || m < 1) {
        return {};
    }

    Matrix matrix(n, std::vector<long long>(m));
    for (auto& row : matrix) {
        for (long long& cell : row) {
            input >> cell;
        }
    }
    return matrix;
}

void writePath(std::ostream& output, const PathResult& result) {
    output << result.penalty << '\n';

    for (std::size_t i = 0; i < result.columns.size(); ++i) {
        if (i > 0) {
            output << ' ';
        }
        output << '(' << i + 1 << ',' << result.columns[i] + 1 << ')';
    }
    output << '\n';
}
