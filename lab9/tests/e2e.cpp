#include <gtest/gtest.h>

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
    for (const auto& file : inputs) {
        SCOPED_TRACE(file.filename().string());
        auto expected = file;
        expected.replace_extension(".out");
        const auto result = run(test_support::readFile(file));
        EXPECT_EQ(result.exitCode, 0);
        EXPECT_TRUE(result.err.empty());
        EXPECT_EQ(result.out, test_support::readFile(expected));
    }
}

TEST_P(E2eTest, HandlesMaximumSizesAndNegativeDistances) {
    std::string input = "300000 100000 300000 200000\n";
    for (int v = 200001; v <= 300000; ++v) {
        input += std::to_string(v) + " " + std::to_string(v - 1) + " -1000000000\n";
    }
    const auto result = run(input);
    ASSERT_EQ(result.exitCode, 0);
    EXPECT_TRUE(result.err.empty());
    EXPECT_EQ(result.out, "-100000000000000\n");
}

TEST_P(E2eTest, HandlesWhitespaceAndMissingEdges) {
    const auto valid = run("  3\t2 2 1\r\n2 3 7\r\n3 1 -9");
    EXPECT_EQ(valid.exitCode, 0);
    EXPECT_EQ(valid.out, "-2\n");
    const auto invalid = run("4 2 1 4\n1 3 4\n3 4");
    EXPECT_EQ(invalid.exitCode, 1);
    EXPECT_TRUE(invalid.out.empty());
}

INSTANTIATE_TEST_SUITE_P(Binaries, E2eTest,
                         ::testing::Values(std::string(LAB9_MAIN_PATH),
                                           std::string(LAB9_SOLUTION_PATH)),
                         [](const ::testing::TestParamInfo<std::string>& param) {
                             return param.index == 0 ? std::string("Main")
                                                     : std::string("Solution");
                         });

}
