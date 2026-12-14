#include <gtest/gtest.h>

#include <cstddef>
#include <random>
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
        EXPECT_EQ(result.err, "");
        EXPECT_EQ(result.out, test_support::readFile(expectedPath));
    }
}

TEST_P(E2eTest, HandlesCrlfLines) {
    const auto compressed = run("compress\r\nabracadabra\r\n");
    EXPECT_EQ(compressed.exitCode, 0);
    EXPECT_EQ(compressed.out, "0 0 a\n0 0 b\n0 0 r\n3 1 c\n2 1 d\n7 4\n");

    const auto decompressed = run("decompress\r\n0 0 a\r\n1 2 b\r\n3 3\r\n");
    EXPECT_EQ(decompressed.exitCode, 0);
    EXPECT_EQ(decompressed.out, "aaabaab\n");
}

TEST_P(E2eTest, RoundTripsLongRandomText) {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> letter(0, 3);
    std::string text(300000, 'a');
    for (char& symbol : text) {
        symbol = static_cast<char>('a' + letter(generator));
    }
    const auto compressed = run("compress\n" + text + "\n");
    ASSERT_EQ(compressed.exitCode, 0);
    const auto decompressed = run("decompress\n" + compressed.out);
    ASSERT_EQ(decompressed.exitCode, 0);
    EXPECT_EQ(decompressed.out, text + "\n");
}

TEST_P(E2eTest, CompressesLongRun) {
    const std::size_t length = 1000000;
    const auto compressed = run("compress\n" + std::string(length, 'k') + "\n");
    EXPECT_EQ(compressed.exitCode, 0);
    EXPECT_EQ(compressed.out, "0 0 k\n1 " + std::to_string(length - 1) + "\n");

    const auto decompressed = run("decompress\n0 0 k\n1 " + std::to_string(length - 1) + "\n");
    EXPECT_EQ(decompressed.exitCode, 0);
    EXPECT_EQ(decompressed.out, std::string(length, 'k') + "\n");
}

TEST_P(E2eTest, RejectsUnknownCommand) {
    for (const auto* text : {"", "pack abc\n"}) {
        const auto result = run(text);
        EXPECT_EQ(result.exitCode, 1) << text;
        EXPECT_TRUE(result.out.empty()) << text;
    }
}

INSTANTIATE_TEST_SUITE_P(Binaries, E2eTest,
                         ::testing::Values(std::string(COURSEWORK_MAIN_PATH),
                                           std::string(COURSEWORK_SOLUTION_PATH)),
                         [](const ::testing::TestParamInfo<std::string>& paramInfo) {
                             return paramInfo.index == 0 ? std::string("Main")
                                                         : std::string("Solution");
                         });

}
