#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<long long>>;

struct PathResult {
    long long penalty = 0;
    std::vector<int> columns;
};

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

int cheapestColumn(const std::vector<long long>& row, int left, int right) {
    left = std::max(left, 0);
    right = std::min(right, static_cast<int>(row.size()) - 1);

    int best = left;
    for (int k = left + 1; k <= right; ++k) {
        if (row[k] < row[best]) {
            best = k;
        }
    }
    return best;
}

PathResult findMinPath(Matrix dp) {
    const int n = static_cast<int>(dp.size());
    const int m = static_cast<int>(dp[0].size());

    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            dp[i][j] += dp[i - 1][cheapestColumn(dp[i - 1], j - 1, j + 1)];
        }
    }

    std::vector<int> columns(n);
    columns[n - 1] = cheapestColumn(dp[n - 1], 0, m - 1);
    for (int i = n - 2; i >= 0; --i) {
        columns[i] = cheapestColumn(dp[i], columns[i + 1] - 1, columns[i + 1] + 1);
    }

    return {dp[n - 1][columns[n - 1]], columns};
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

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const Matrix matrix = readMatrix(std::cin);
    if (matrix.empty()) {
        return 1;
    }

    writePath(std::cout, findMinPath(matrix));
}
