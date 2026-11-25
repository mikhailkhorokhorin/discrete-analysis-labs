#include "ordering.hpp"

#include <gtest/gtest.h>

#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string order(const std::string& input) {
    std::istringstream stream(input);
    std::ostringstream output;
    runOrdering(stream, output);
    return output.str();
}

std::string errorOf(const std::string& input) {
    try {
        order(input);
    } catch (const std::invalid_argument& error) {
        return error.what();
    }
    return "";
}

TEST(FormatOrderTest, SeparatesObjectsBySpaces) {
    EXPECT_EQ(formatOrder(std::vector<std::size_t>{}), "");
    EXPECT_EQ(formatOrder(std::vector<std::size_t>{7}), "7");
    EXPECT_EQ(formatOrder(std::vector<std::size_t>{1, 2, 3}), "1 2 3");
}

TEST(RunOrderingTest, SolvesStatementExample) {
    EXPECT_EQ(order("3 2\n1 2\n2 3\n"), "1 2 3\n");
}

TEST(RunOrderingTest, PrintsMinusOneForCycles) {
    EXPECT_EQ(order("2 2\n1 2\n2 1\n"), "-1\n");
    EXPECT_EQ(order("1 1\n1 1\n"), "-1\n");
}

TEST(RunOrderingTest, HandlesEmptyGraphsAndAnyWhitespace) {
    EXPECT_EQ(order("3 0\n"), "1 2 3\n");
    EXPECT_EQ(order("0 0\n"), "\n");
    EXPECT_EQ(order("3 1\r\n3\t1\r\n"), "2 3 1\n");
    EXPECT_EQ(order("  3 1 3 1  "), "2 3 1\n");
}

TEST(RunOrderingTest, ReportsInvalidInput) {
    EXPECT_EQ(errorOf(""), "unexpected end of input");
    EXPECT_EQ(errorOf("3"), "unexpected end of input");
    EXPECT_EQ(errorOf("x 1\n"), "invalid number 'x'");
    EXPECT_EQ(errorOf("3 -1\n"), "invalid number '-1'");
    EXPECT_EQ(errorOf("3 2\n1 2\n"), "unexpected end of input");
    EXPECT_EQ(errorOf("3 2\n1 2\n3\n"), "unexpected end of input");
    EXPECT_EQ(errorOf("3 1\n1 4\n"), "object 4 is out of range");
    EXPECT_EQ(errorOf("3 2\n1 2\n0 3\n"), "object 0 is out of range");
    EXPECT_EQ(errorOf("3 1\n1 2.5\n"), "invalid number '2.5'");
    EXPECT_EQ(errorOf("3 1\n1 2\n"), "");
}

}
