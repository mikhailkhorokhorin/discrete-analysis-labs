#include "min_path.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <random>
#include <string>
#include <vector>

namespace {

long long bruteForce(const Matrix& matrix, std::size_t row, std::size_t column) {
    const auto here = std::stoll(matrix[row][column]);
    if (row + 1 == matrix.size()) {
        return here;
    }
    const std::size_t first = column == 0 ? 0 : column - 1;
    const std::size_t last = std::min(column + 1, matrix[row].size() - 1);
    long long best = bruteForce(matrix, row + 1, first);
    for (std::size_t next = first + 1; next <= last; ++next) {
        best = std::min(best, bruteForce(matrix, row + 1, next));
    }
    return here + best;
}

long long bruteForce(const Matrix& matrix) {
    long long best = bruteForce(matrix, 0, 0);
    for (std::size_t column = 1; column < matrix.front().size(); ++column) {
        best = std::min(best, bruteForce(matrix, 0, column));
    }
    return best;
}

void expectValidPath(const Matrix& matrix, const PathResult& result) {
    ASSERT_EQ(result.columns.size(), matrix.size());
    long long sum = 0;
    for (std::size_t row = 0; row < matrix.size(); ++row) {
        const int column = result.columns[row];
        ASSERT_GE(column, 0);
        ASSERT_LT(column, static_cast<int>(matrix[row].size()));
        if (row > 0) {
            EXPECT_LE(std::abs(column - result.columns[row - 1]), 1);
        }
        sum += std::stoll(matrix[row][column]);
    }
    EXPECT_EQ(std::to_string(sum), result.penalty);
}

TEST(FindMinPathTest, SolvesStatementExample) {
    const PathResult result = findMinPath({{"3", "1", "2"}, {"7", "4", "5"}, {"8", "6", "3"}});
    EXPECT_EQ(result.penalty, "8");
    EXPECT_EQ(result.columns, (std::vector<int>{1, 1, 2}));
}

TEST(FindMinPathTest, FollowsDiagonalMoves) {
    const PathResult right = findMinPath(
        {{"1", "100", "100", "100"}, {"100", "1", "100", "100"}, {"100", "100", "1", "100"}});
    EXPECT_EQ(right.penalty, "3");
    EXPECT_EQ(right.columns, (std::vector<int>{0, 1, 2}));
    const PathResult left =
        findMinPath({{"100", "100", "1"}, {"100", "1", "100"}, {"1", "100", "100"}});
    EXPECT_EQ(left.penalty, "3");
    EXPECT_EQ(left.columns, (std::vector<int>{2, 1, 0}));
}

TEST(FindMinPathTest, CannotJumpOverAColumn) {
    const Matrix matrix = {{"1", "50", "50"}, {"50", "50", "1"}};
    const PathResult result = findMinPath(matrix);
    EXPECT_EQ(result.penalty, "51");
    expectValidPath(matrix, result);
}

TEST(FindMinPathTest, StaysInsideBorderColumns) {
    const PathResult left = findMinPath({{"1", "5"}, {"1", "5"}, {"1", "5"}});
    EXPECT_EQ(left.columns, (std::vector<int>{0, 0, 0}));
    const PathResult right = findMinPath({{"5", "1"}, {"5", "1"}, {"5", "1"}});
    EXPECT_EQ(right.columns, (std::vector<int>{1, 1, 1}));
}

TEST(FindMinPathTest, BreaksTiesTowardsTheLeftmostColumn) {
    const PathResult result = findMinPath({{"1", "1", "1"}, {"1", "1", "1"}});
    EXPECT_EQ(result.penalty, "2");
    EXPECT_EQ(result.columns, (std::vector<int>{0, 0}));

    const PathResult leftParent = findMinPath({{"1", "1"}, {"5", "1"}});
    EXPECT_EQ(leftParent.penalty, "2");
    EXPECT_EQ(leftParent.columns, (std::vector<int>{0, 1}));

    const PathResult centerParent = findMinPath({{"2", "1", "1"}, {"9", "9", "1"}});
    EXPECT_EQ(centerParent.penalty, "2");
    EXPECT_EQ(centerParent.columns, (std::vector<int>{1, 2}));
}

TEST(FindMinPathTest, HandlesSingleColumnAndSingleRow) {
    EXPECT_EQ(findMinPath({{"4"}, {"5"}, {"6"}}).penalty, "15");
    const PathResult row = findMinPath({{"7", "3", "9"}});
    EXPECT_EQ(row.penalty, "3");
    EXPECT_EQ(row.columns, (std::vector<int>{1}));
}

TEST(FindMinPathTest, MatchesBruteForceOnRandomMatrices) {
    std::mt19937 generator(6);
    std::uniform_int_distribution<std::size_t> size(1, 7);
    std::uniform_int_distribution<int> value(-5, 5);
    for (int round = 0; round < 500; ++round) {
        std::vector matrix(size(generator), std::vector<std::string>(size(generator)));
        for (auto& row : matrix) {
            for (auto& cell : row) {
                cell = std::to_string(value(generator));
            }
        }
        const PathResult result = findMinPath(matrix);
        ASSERT_EQ(result.penalty, std::to_string(bruteForce(matrix)));
        expectValidPath(matrix, result);
    }
}

}
