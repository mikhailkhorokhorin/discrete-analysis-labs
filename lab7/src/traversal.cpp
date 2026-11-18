#include "traversal.hpp"

#include <cctype>
#include <istream>
#include <ostream>

Matrix readMatrix(std::istream& input) {
    int n, m;
    if (!(input >> n >> m) || n < 2 || n > 1000 || m < 2 || m > 1000) {
        return {};
    }

    Matrix matrix(n, std::vector<unsigned long long>(m));
    for (auto& row : matrix) {
        for (auto& cell : row) {
            if ((input >> std::ws).peek() == '-' || !(input >> cell) ||
                (!std::isspace(input.peek()) && !input.eof())) {
                return {};
            }
        }
    }
    return matrix;
}

void writePath(std::ostream& output, const PathResult& result) {
    output << result.penalty << '\n';
    for (int i = 0; i < static_cast<int>(result.columns.size()); ++i) {
        output << (i ? " (" : "(") << i + 1 << ',' << result.columns[i] + 1 << ')';
    }
    output << '\n';
}
