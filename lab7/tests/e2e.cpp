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

TEST_P(E2eTest, RejectsMissingDimensions) {
    for (const auto* text : {"", "0 5\n", "x y\n"}) {
        const auto result = run(text);
        EXPECT_EQ(result.exitCode, 1) << text;
        EXPECT_TRUE(result.out.empty()) << text;
    }
}

TEST_P(E2eTest, SolvesNegativeAndNearLimitPenalties) {
    const auto negative = run("2 3\n-1 -9 -1\n-2 5 -3\n");
    EXPECT_EQ(negative.exitCode, 0);
    EXPECT_EQ(negative.out, "-12\n(1,2) (2,3)\n");

    const auto large =
        run("2 2\n4611686018427387904 9223372036854775807\n"
            "4611686018427387903 4611686018427387903\n");
    EXPECT_EQ(large.exitCode, 0);
    EXPECT_EQ(large.out, "9223372036854775807\n(1,1) (2,1)\n");
}

INSTANTIATE_TEST_SUITE_P(Binaries, E2eTest,
                         ::testing::Values(std::string(LAB7_MAIN_PATH),
                                           std::string(LAB7_SOLUTION_PATH)),
                         [](const ::testing::TestParamInfo<std::string>& paramInfo) {
                             return paramInfo.index == 0 ? std::string("Main")
                                                         : std::string("Solution");
                         });

}
