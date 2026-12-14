#include "paths.hpp"

#include <gtest/gtest.h>

#include <sstream>

namespace {

TEST(PathsTest, ReadsDirectedEdgesAndConvertsLabels) {
    std::istringstream input("3 1\r\n3\t1\r\n3 1 -5");
    const auto problem = readProblem(input);
    if (!problem) {
        FAIL() << "Valid input should produce a graph";
    }
    EXPECT_EQ(problem->start, 2);
    EXPECT_EQ(problem->finish, 0);
    ASSERT_EQ(problem->graph.size(), 3U);
    ASSERT_EQ(problem->graph[2].size(), 1U);
    EXPECT_EQ(problem->graph[2][0].to, 0);
    EXPECT_EQ(problem->graph[2][0].weight, -5);
    EXPECT_TRUE(problem->graph[0].empty());
}

TEST(PathsTest, RejectsTruncatedInputAndInvalidLabels) {
    for (auto text : {"", "0 0 1 1", "3 -1 1 2", "3 0 0 2", "2 0 1 3", "3 2 1 2\n1 2 4",
                      "3 1 1 2\n0 2 4", "3 1 1 2\n1 4 6", "3 1 1 2\n1 2 nope"}) {
        std::istringstream input(text);
        EXPECT_FALSE(readProblem(input)) << text;
    }
}

TEST(PathsTest, DistinguishesNegativeAndZeroDistancesFromNoPath) {
    std::ostringstream output;
    writeDistance(output, -1);
    writeDistance(output, 0);
    writeDistance(output, std::nullopt);
    EXPECT_EQ(output.str(), "-1\n0\nNo solution\n");
}

}
