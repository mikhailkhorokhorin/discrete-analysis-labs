#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <ratio>
#include <vector>

#include "min_path.hpp"
#include "traversal.hpp"

namespace {

using Clock = std::chrono::steady_clock;
using Duration = std::chrono::duration<double, std::micro>;

constexpr std::size_t RUNS = 5;
constexpr std::size_t BRUTE_FORCE_LIMIT = 30000000;
constexpr std::size_t BRANCHES = 3;

using Timings = std::array<double, RUNS>;

double elapsedSince(Clock::time_point start) {
    return Duration(Clock::now() - start).count();
}

double median(Timings timings) {
    std::ranges::sort(timings);
    return timings[RUNS / 2];
}

bool bruteForceFits(const Matrix& matrix) {
    std::size_t paths = matrix.front().size();
    for (std::size_t row = 1; row < matrix.size(); ++row) {
        if (paths > BRUTE_FORCE_LIMIT / BRANCHES) {
            return false;
        }
        paths *= BRANCHES;
    }
    return true;
}

long long searchPaths(const Matrix& matrix, std::size_t row, std::size_t column) {
    const long long here = matrix[row][column];
    if (row + 1 == matrix.size()) {
        return here;
    }
    const std::size_t first = column == 0 ? 0 : column - 1;
    const std::size_t last = std::min(column + 1, matrix[row].size() - 1);
    long long best = searchPaths(matrix, row + 1, first);
    for (std::size_t next = first + 1; next <= last; ++next) {
        best = std::min(best, searchPaths(matrix, row + 1, next));
    }
    return here + best;
}

long long bruteForce(const Matrix& matrix) {
    long long best = searchPaths(matrix, 0, 0);
    for (std::size_t column = 1; column < matrix.front().size(); ++column) {
        best = std::min(best, searchPaths(matrix, 0, column));
    }
    return best;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(1);

    const auto matrix = readMatrix(std::cin);

    if (matrix.empty()) {
        return 1;
    }

    Timings dynamicTimes{};
    PathResult dynamic;
    for (double& time : dynamicTimes) {
        const auto start = Clock::now();
        dynamic = findMinPath(matrix);
        time = elapsedSince(start);
    }
    std::cout << "DP time: " << median(dynamicTimes) << "us\n";
    std::cout << "DP penalty: " << dynamic.penalty << "\n";

    if (!bruteForceFits(matrix)) {
        std::cout << "Brute force skipped: input is too large\n";
        return 0;
    }

    Timings bruteTimes{};
    long long brute = 0;
    for (double& time : bruteTimes) {
        const auto start = Clock::now();
        brute = bruteForce(matrix);
        time = elapsedSince(start);
    }

    const bool equal = brute == dynamic.penalty;
    std::cout << "Brute force time: " << median(bruteTimes) << "us\n";
    std::cout << "Brute force penalty: " << brute << "\n";
    std::cout << "Results equal: " << (equal ? "yes" : "no") << "\n";
    return equal ? 0 : 1;
}
