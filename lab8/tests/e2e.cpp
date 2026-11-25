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
    const auto result = run("3 2\r\n3 2\r\n2 1\r\n");
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out, "3 2 1\n");
}

TEST_P(E2eTest, SortsLongReversedChain) {
    const std::size_t count = 100000;
    std::string input = std::to_string(count) + " " + std::to_string(count - 1) + "\n";
    std::string expected;
    for (std::size_t object = count; object > 1; --object) {
        input += std::to_string(object) + " " + std::to_string(object - 1) + "\n";
    }
    for (std::size_t object = count; object > 0; --object) {
        expected += std::to_string(object) + (object == 1 ? "\n" : " ");
    }
    const auto result = run(input);
    EXPECT_EQ(result.exitCode, 0);
    EXPECT_EQ(result.out, expected);
}

TEST_P(E2eTest, ReportsInvalidInput) {
    const auto range = run("3 1\n1 5\n");
    EXPECT_EQ(range.exitCode, 1);
    EXPECT_EQ(range.out, "");
    EXPECT_EQ(range.err, "ERROR: object 5 is out of range\n");

    const auto missing = run("3 2\n1 2\n");
    EXPECT_EQ(missing.exitCode, 1);
    EXPECT_EQ(missing.out, "");
    EXPECT_EQ(missing.err, "ERROR: unexpected end of input\n");

    const auto overflow = run("3 1\n1 18446744073709551616\n");
    EXPECT_EQ(overflow.exitCode, 1);
    EXPECT_EQ(overflow.err, "ERROR: invalid number '18446744073709551616'\n");

    const auto empty = run(" \n\t\n");
    EXPECT_EQ(empty.exitCode, 1);
    EXPECT_EQ(empty.err, "ERROR: unexpected end of input\n");
}

INSTANTIATE_TEST_SUITE_P(Binaries, E2eTest,
                         ::testing::Values(std::string(LAB8_MAIN_PATH),
                                           std::string(LAB8_SOLUTION_PATH)),
                         [](const ::testing::TestParamInfo<std::string>& paramInfo) {
                             return paramInfo.index == 0 ? std::string("Main")
                                                         : std::string("Solution");
                         });

}
