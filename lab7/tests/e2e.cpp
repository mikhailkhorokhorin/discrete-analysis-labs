#include <gtest/gtest.h>

#include <cstddef>
#include <filesystem>
#include <string>

#include "test_support/process.hpp"

namespace {

class E2eTest : public ::testing::TestWithParam<std::string> {
protected:
    [[nodiscard]] test_support::ProcessResult run(const std::string& input) const {
        const test_support::TempDir workDir;
        return test_support::runProcess(GetParam(), {}, input, workDir.path());
    }
};

TEST_P(E2eTest, MatchesExpectedOutputs) {
    const auto inputs = test_support::inputFiles(TEST_DATA_DIR);
    ASSERT_FALSE(inputs.empty());
    for (const auto& inputPath : inputs) {
        SCOPED_TRACE(inputPath.filename().string());
        auto expectedPath = inputPath;
        expectedPath.replace_extension(".out");
        const auto result = run(test_support::readFile(inputPath));
        EXPECT_EQ(result.exitCode, 0);
        EXPECT_EQ(result.out, test_support::readFile(expectedPath));
    }
}

TEST_P(E2eTest, HandlesCrlfLines) {
    const auto result = run("2 3\r\n4 1 4\r\n2 9 9\r\n");
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out, "3\n(1,2) (2,1)\n");
}

TEST_P(E2eTest, SolvesMaximalMatrix) {
    const std::size_t size = 1000;
    std::string input = std::to_string(size) + " " + std::to_string(size) + "\n";
    std::string expectedPath;
    for (std::size_t row = 1; row <= size; ++row) {
        for (std::size_t column = 1; column <= size; ++column) {
            input += column == size ? "1\n" : "1000000 ";
        }
        expectedPath +=
            (row == 1 ? "(" : " (") + std::to_string(row) + "," + std::to_string(size) + ")";
    }
    const auto result = run(input);
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out, std::to_string(size) + "\n" + expectedPath + "\n");
}

TEST_P(E2eTest, ReportsInvalidInput) {
    const auto missing = run("3 3\n1 2 3\n4 5 6\n");
    EXPECT_EQ(missing.exitCode, 1);
    EXPECT_TRUE(missing.out.empty());

    const auto size = run("0 5\n");
    EXPECT_EQ(size.exitCode, 1);
    EXPECT_TRUE(size.out.empty());

    const auto garbage = run("2 2\n1 2\nx 4\n");
    EXPECT_EQ(garbage.exitCode, 1);
    EXPECT_TRUE(garbage.out.empty());

    const auto empty = run("");
    EXPECT_EQ(empty.exitCode, 1);
    EXPECT_TRUE(empty.out.empty());
}

TEST_P(E2eTest, SolvesPreviouslyRejectedLargePenalties) {
    const auto large =
        run("2 2\n18446744073709551616 18446744073709551617\n"
            "18446744073709551617 18446744073709551616\n");
    EXPECT_EQ(large.exitCode, 0);
    EXPECT_EQ(large.out, "36893488147419103232\n(1,1) (2,2)\n");

    const auto carry = run("2 2\n18446744073709551615 18446744073709551615\n1 2\n");
    EXPECT_EQ(carry.exitCode, 0);
    EXPECT_EQ(carry.out, "18446744073709551616\n(1,1) (2,1)\n");
}

INSTANTIATE_TEST_SUITE_P(Binaries, E2eTest,
                         ::testing::Values(std::string(LAB7_MAIN_PATH),
                                           std::string(LAB7_SOLUTION_PATH)),
                         [](const ::testing::TestParamInfo<std::string>& paramInfo) {
                             return paramInfo.index == 0 ? std::string("Main")
                                                         : std::string("Solution");
                         });

}
