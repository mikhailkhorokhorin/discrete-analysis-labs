#include "suffix_array.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::vector<int> sortSuffixes(std::string_view text) {
    std::vector<int> order(text.size());
    std::iota(order.begin(), order.end(), 0);
    std::ranges::sort(order,
                      [text](int lhs, int rhs) { return text.substr(lhs) < text.substr(rhs); });
    return order;
}

TEST(SuffixArrayTest, SortsKnownTexts) {
    EXPECT_EQ(buildSuffixArray(""), std::vector<int>{});
    EXPECT_EQ(buildSuffixArray("a"), std::vector<int>{0});
    EXPECT_EQ(buildSuffixArray("banana"), (std::vector<int>{5, 3, 1, 0, 4, 2}));
    EXPECT_EQ(buildSuffixArray("aaaa"), (std::vector<int>{3, 2, 1, 0}));
    EXPECT_EQ(buildSuffixArray("abracadabra"),
              (std::vector<int>{10, 7, 0, 3, 5, 8, 1, 4, 6, 9, 2}));
}

TEST(SuffixArrayTest, MatchesSortingOnRandomTexts) {
    std::mt19937 generator(5);
    for (int alphabet : {1, 2, 3, 26}) {
        std::uniform_int_distribution<int> letter(0, alphabet - 1);
        for (int round = 0; round < 200; ++round) {
            std::string text(generator() % 40, 'a');
            for (char& symbol : text) {
                symbol = static_cast<char>('a' + letter(generator));
            }
            ASSERT_EQ(buildSuffixArray(text), sortSuffixes(text)) << text;
        }
    }
}

TEST(SuffixArrayTest, SortsPeriodicTexts) {
    std::string text;
    for (int k = 0; k < 500; ++k) {
        text += "abaab";
    }
    EXPECT_EQ(buildSuffixArray(text), sortSuffixes(text));
}

}
