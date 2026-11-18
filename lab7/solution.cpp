#include <algorithm>
#include <cctype>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>

using Matrix = std::vector<std::vector<unsigned long long>>;

struct PathResult {
    unsigned long long penalty;
    std::vector<int> columns;
};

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

PathResult findMinPath(Matrix dp) {
    const int n = static_cast<int>(dp.size());
    const int m = static_cast<int>(dp[0].size());
    std::vector parent(n, std::vector<int>(m, 0));

    const auto cheapest = [&](int i, int left, int right, unsigned long long limit) {
        int best = -1;
        for (int k = std::max(0, left); k < m && k <= right; ++k) {
            if (parent[i][k] >= 0 && dp[i][k] <= limit && (best < 0 || dp[i][k] < dp[i][best])) {
                best = k;
            }
        }
        return best;
    };

    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            const int k = cheapest(i - 1, j - 1, j + 1, ULLONG_MAX - dp[i][j]);
            parent[i][j] = k;
            if (k >= 0) {
                dp[i][j] += dp[i - 1][k];
            }
        }
    }

    int j = cheapest(n - 1, 0, m - 1, ULLONG_MAX);
    if (j < 0) {
        return {};
    }

    PathResult result{dp.back()[j], std::vector<int>(n)};
    for (int i = n - 1; i >= 0; --i) {
        result.columns[i] = j;
        j = parent[i][j];
    }
    return result;
}

void writePath(std::ostream& output, const PathResult& result) {
    output << result.penalty << '\n';
    for (int i = 0; i < static_cast<int>(result.columns.size()); ++i) {
        output << (i ? " (" : "(") << i + 1 << ',' << result.columns[i] + 1 << ')';
    }
    output << '\n';
}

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
