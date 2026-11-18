#include "min_path.hpp"

#include <algorithm>
#include <climits>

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
