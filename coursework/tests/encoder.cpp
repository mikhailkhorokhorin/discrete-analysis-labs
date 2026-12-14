#include "encoder.hpp"

#include <gtest/gtest.h>

#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "decoder.hpp"

namespace {

std::vector<Triplet> naiveCompress(std::string_view text) {
    const int n = static_cast<int>(text.size());
    std::vector<Triplet> triplets;
    int start = 0;
    while (start < n) {
        Triplet triplet;
        for (int source = start - 1; source >= 0; --source) {
            int length = 0;
            while (start + length < n && text[source + length] == text[start + length]) {
                ++length;
            }
            if (length > triplet.length) {
                triplet.offset = start - source;
                triplet.length = length;
            }
        }

        const int end = start + triplet.length;
        if (end < n) {
            triplet.next = text[end];
        }
        triplets.push_back(triplet);
        start = end + 1;
    }
    return triplets;
}

std::string randomText(std::mt19937& generator, int length, int alphabet) {
    std::uniform_int_distribution<int> letter(0, alphabet - 1);
    std::string text(length, 'a');
    for (char& symbol : text) {
        symbol = static_cast<char>('a' + letter(generator));
    }
    return text;
}

TEST(CompressTest, EncodesStatementExample) {
    const std::vector<Triplet> expected = {{0, 0, 'a'}, {0, 0, 'b'}, {0, 0, 'r'},
                                           {3, 1, 'c'}, {2, 1, 'd'}, {7, 4, std::nullopt}};
    EXPECT_EQ(compress("abracadabra"), expected);
}

TEST(CompressTest, LetsTheMatchOverlapTheCurrentPhrase) {
    EXPECT_EQ(compress("aaaa"), (std::vector<Triplet>{{0, 0, 'a'}, {1, 3, std::nullopt}}));
    EXPECT_EQ(compress("abababx"), (std::vector<Triplet>{{0, 0, 'a'}, {0, 0, 'b'}, {2, 4, 'x'}}));
}

TEST(CompressTest, TakesTheNearestOfEqualMatches) {
    EXPECT_EQ(compress("abxabyab"),
              (std::vector<Triplet>{
                  {0, 0, 'a'}, {0, 0, 'b'}, {0, 0, 'x'}, {3, 2, 'y'}, {3, 2, std::nullopt}}));
}

TEST(CompressTest, HandlesTinyTexts) {
    EXPECT_TRUE(compress("").empty());
    EXPECT_EQ(compress("z"), (std::vector<Triplet>{{0, 0, 'z'}}));
    EXPECT_EQ(compress("zz"), (std::vector<Triplet>{{0, 0, 'z'}, {1, 1, std::nullopt}}));
}

TEST(CompressTest, MatchesNaiveEncoderOnRandomTexts) {
    std::mt19937 generator(77);
    for (int alphabet : {1, 2, 3, 26}) {
        for (int round = 0; round < 300; ++round) {
            const std::string text =
                randomText(generator, static_cast<int>(generator() % 60), alphabet);
            ASSERT_EQ(compress(text), naiveCompress(text)) << text;
        }
    }
}

TEST(CompressTest, MatchesNaiveEncoderOnStructuredTexts) {
    std::string fibonacci = "a";
    while (fibonacci.size() < 2000) {
        std::string next;
        for (char letter : fibonacci) {
            next += letter == 'a' ? "ab" : "a";
        }
        fibonacci = next;
    }
    EXPECT_EQ(compress(fibonacci), naiveCompress(fibonacci));

    std::string periodic;
    for (int k = 0; k < 300; ++k) {
        periodic += k % 7 == 0 ? "abcab" : "abc";
    }
    EXPECT_EQ(compress(periodic), naiveCompress(periodic));
}

TEST(CompressTest, RoundTripsLongTexts) {
    std::mt19937 generator(11);
    for (int alphabet : {2, 26}) {
        const std::string text = randomText(generator, 200000, alphabet);
        EXPECT_EQ(decompress(compress(text)), text);
    }
}

}
