#include "decoder.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

namespace {

TEST(DecompressTest, DecodesStatementExample) {
    const std::vector<Triplet> triplets = {{0, 0, 'a'}, {0, 0, 'b'}, {0, 0, 'r'},
                                           {3, 1, 'c'}, {2, 1, 'd'}, {7, 4, std::nullopt}};
    EXPECT_EQ(decompress(triplets), "abracadabra");
}

TEST(DecompressTest, CopiesOverlappingSources) {
    EXPECT_EQ(decompress({{0, 0, 'm'}, {1, 9, 'n'}, {2, 3, std::nullopt}}), "mmmmmmmmmmnmnm");
    EXPECT_EQ(decompress({{0, 0, 'a'}, {0, 0, 'b'}, {2, 5, 'c'}}), "abababac");
}

TEST(DecompressTest, HandlesEmptyInput) {
    EXPECT_EQ(decompress({}), "");
}

}
