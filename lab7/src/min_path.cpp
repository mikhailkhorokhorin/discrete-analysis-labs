#include "min_path.hpp"

#include <algorithm>
#include <utility>

namespace {

bool smallerMagnitude(std::string_view a, std::string_view b) {
    return a.size() == b.size() ? a < b : a.size() < b.size();
}

}

bool lessPenalty(std::string_view a, std::string_view b) {
    if (a.front() == '-' && b.front() == '-') {
        return smallerMagnitude(b, a);
    }
    if (a.front() == '-' || b.front() == '-') {
        return a.front() == '-';
    }
    return smallerMagnitude(a, b);
}

std::string addPenalties(std::string_view a, std::string_view b) {
    bool negative = a.front() == '-';
    const bool subtract = negative != (b.front() == '-');
    a.remove_prefix(negative);
    b.remove_prefix(b.front() == '-');

    if (smallerMagnitude(a, b)) {
        std::swap(a, b);
        if (subtract) {
            negative = !negative;
        }
    }

    std::string digits;
    int carry = 0;
    while (!a.empty()) {
        int digit = a.back() - '0' + carry;
        a.remove_suffix(1);
        if (!b.empty()) {
            const int other = b.back() - '0';
            digit += subtract ? -other : other;
            b.remove_suffix(1);
        }
        carry = digit < 0 ? -1 : digit / 10;
        digits += static_cast<char>('0' + digit - 10 * carry);
    }
    if (carry > 0) {
        digits += '1';
    }
    while (digits.size() > 1 && digits.back() == '0') {
        digits.pop_back();
    }
    if (negative && digits != "0") {
        digits += '-';
    }
    std::ranges::reverse(digits);
    return digits;
}

PathResult findMinPath(Matrix dp) {
    if (dp.empty() || dp.front().empty()) {
        return {};
    }
    const int n = static_cast<int>(dp.size());
    const int m = static_cast<int>(dp.front().size());

    const auto cheapest = [&](int i, int left, int right) {
        const auto& row = dp[i];
        const auto first = row.begin() + std::max(0, left);
        const auto end = row.begin() + std::min(m, right + 1);
        return static_cast<int>(std::min_element(first, end, lessPenalty) - row.begin());
    };

    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            const int k = cheapest(i - 1, j - 1, j + 1);
            dp[i][j] = addPenalties(dp[i][j], dp[i - 1][k]);
        }
    }

    int j = cheapest(n - 1, 0, m - 1);
    PathResult result{dp.back()[j], std::vector<int>(n)};
    result.columns.back() = j;
    for (int i = n - 2; i >= 0; --i) {
        j = cheapest(i, j - 1, j + 1);
        result.columns[i] = j;
    }
    return result;
}
