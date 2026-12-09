#include "traversal.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

#include "min_path.hpp"

namespace {

std::string traverse(const std::string& input) {
    std::istringstream stream(input);
    std::ostringstream output;
    writePath(output, findMinPath(readMatrix(stream)));
    return output.str();
}

TEST(WritePathTest, PrintsOneBasedCoordinatesSeparatedBySpaces) {
    std::ostringstream output;
    writePath(output, {"8", {1, 1, 2}});
    EXPECT_EQ(output.str(), "8\n(1,2) (2,2) (3,3)\n");
}

TEST(ReadMatrixTest, ReadsRowsInOrder) {
    std::istringstream stream("2 3\n1 2 3\n4 5 6\n");
    EXPECT_EQ(readMatrix(stream), (Matrix{{"1", "2", "3"}, {"4", "5", "6"}}));
}

TEST(RunTraversalTest, SolvesStatementExample) {
    EXPECT_EQ(traverse("3 3\n3 1 2\n7 4 5\n8 6 3\n"), "8\n(1,2) (2,2) (3,3)\n");
}

TEST(RunTraversalTest, AcceptsAnyWhitespaceLayout) {
    EXPECT_EQ(traverse("2 2\r\n5 1\r\n1 5\r\n"), "2\n(1,2) (2,1)\n");
    EXPECT_EQ(traverse("  2\t2 5\n\n1 1\n 5  "), "2\n(1,2) (2,1)\n");
}

TEST(RunTraversalTest, PrintsLargePenalties) {
    EXPECT_EQ(traverse("2 2\n4000000000000000000 5000000000000000000\n"
                       "4000000000000000000 5000000000000000000\n"),
              "8000000000000000000\n(1,1) (2,1)\n");
}

TEST(RunTraversalTest, ReadsDecimalWithLeadingZeros) {
    EXPECT_EQ(traverse("02 002\n008 010\n000 009\n"), "8\n(1,1) (2,1)\n");
}

TEST(RunTraversalTest, RejectsInvalidInput) {
    for (const auto* text : {"", "3", "0 3\n", "2 1001\n", "2 x\n", "-2 2\n", "2 2\n1 2\n3\n",
                             "2 2\n1 2\n3 -\n", "2 2\n1 2\n3 4.5\n"}) {
        std::istringstream input(text);
        EXPECT_TRUE(readMatrix(input).empty()) << text;
    }
}

}
