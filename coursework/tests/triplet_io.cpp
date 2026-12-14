#include "triplet_io.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <vector>

namespace {

TEST(ReadTripletsTest, ReadsOptionalLastLetter) {
    std::istringstream input("0 0 a\n1 2 b\n3 3\n");
    EXPECT_EQ(readTriplets(input),
              (std::vector<Triplet>{{0, 0, 'a'}, {1, 2, 'b'}, {3, 3, std::nullopt}}));
}

TEST(ReadTripletsTest, AcceptsAnyWhitespace) {
    std::istringstream input("  0 0 a\r\n1\t2 b 3 3  ");
    EXPECT_EQ(readTriplets(input),
              (std::vector<Triplet>{{0, 0, 'a'}, {1, 2, 'b'}, {3, 3, std::nullopt}}));
}

TEST(ReadTripletsTest, ReadsNothingFromEmptyInput) {
    std::istringstream input("\n");
    EXPECT_TRUE(readTriplets(input).empty());
}

TEST(WriteTripletsTest, OmitsMissingLetter) {
    std::ostringstream output;
    writeTriplets(output, {{0, 0, 'a'}, {7, 4, std::nullopt}});
    EXPECT_EQ(output.str(), "0 0 a\n7 4\n");
}

}
