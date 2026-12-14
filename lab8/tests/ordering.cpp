#include "ordering.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "topological_sort.hpp"

namespace {

std::string order(const std::string& input) {
    std::istringstream stream(input);
    const auto graph = readGraph(stream);
    if (!graph) {
        return "unreadable";
    }

    std::ostringstream output;
    writeOrder(output, topologicalSort(*graph));
    return output.str();
}

TEST(WriteOrderTest, PrintsOneBasedObjectsSeparatedBySpaces) {
    std::ostringstream output;
    writeOrder(output, Order{0, 6, 2});
    writeOrder(output, Order{});
    writeOrder(output, std::nullopt);
    EXPECT_EQ(output.str(), "1 7 3\n\n-1\n");
}

TEST(ReadGraphTest, ReadsDirectedZeroBasedEdges) {
    std::istringstream stream("3 2\n3 1\n1 2\n");
    EXPECT_EQ(readGraph(stream), (Graph{{1}, {}, {0}}));
}

TEST(ReadGraphTest, RejectsBrokenInput) {
    for (const auto* text : {"", "3", "x 1\n", "-1 0\n", "3 -1\n", "3 2\n1 2\n", "3 1\n1 4\n",
                             "3 1\n0 2\n", "3 1\n1 x\n"}) {
        std::istringstream stream(text);
        EXPECT_FALSE(readGraph(stream)) << text;
    }
}

TEST(RunOrderingTest, SolvesStatementExample) {
    EXPECT_EQ(order("3 2\n1 2\n2 3\n"), "1 2 3\n");
}

TEST(RunOrderingTest, PrintsMinusOneForCycles) {
    EXPECT_EQ(order("2 2\n1 2\n2 1\n"), "-1\n");
    EXPECT_EQ(order("1 1\n1 1\n"), "-1\n");
}

TEST(RunOrderingTest, AcceptsAnyWhitespaceLayout) {
    EXPECT_EQ(order("3 0\n"), "1 2 3\n");
    EXPECT_EQ(order("3 1\r\n3\t1\r\n"), "2 3 1\n");
    EXPECT_EQ(order("  3 1 3 1  "), "2 3 1\n");
}

}
