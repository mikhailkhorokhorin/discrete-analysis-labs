#include "traversal.hpp"

#include <istream>
#include <ostream>

Matrix readMatrix(std::istream& input) {
    int n, m;
    if (!(input >> n >> m) || n < 1 || n > 1000 || m < 1 || m > 1000) {
        return {};
    }

    Matrix matrix(n, std::vector<std::string>(m));
    for (auto& row : matrix) {
        for (auto& cell : row) {
            if (!(input >> cell)) {
                return {};
            }
            const bool negative = cell.front() == '-';
            const std::size_t start = negative || cell.front() == '+' ? 1 : 0;
            if (start == cell.size() || cell.find_first_not_of("0123456789", start) != cell.npos) {
                return {};
            }
            const auto digit = cell.find_first_not_of('0', start);
            if (digit == cell.npos) {
                cell = "0";
            } else {
                const std::size_t keepSign = negative ? 1 : 0;
                cell.erase(keepSign, digit - keepSign);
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
