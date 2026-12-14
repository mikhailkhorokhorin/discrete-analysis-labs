#include "max_tree.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <random>
#include <vector>

namespace {

TEST(MaxTreeTest, ReturnsMinusOneForEmptyRanges) {
    MaxTree tree(5);
    EXPECT_EQ(tree.query(0, 5), -1);
    tree.update(2, 7);
    EXPECT_EQ(tree.query(0, 2), -1);
    EXPECT_EQ(tree.query(3, 5), -1);
    EXPECT_EQ(tree.query(2, 2), -1);
    EXPECT_EQ(tree.query(2, 3), 7);
}

TEST(MaxTreeTest, MatchesLinearScan) {
    std::mt19937 generator(3);
    for (int size = 1; size <= 20; ++size) {
        MaxTree tree(size);
        std::vector<int> values(size, -1);
        for (int value = 0; value < 3 * size; ++value) {
            const int index = static_cast<int>(generator() % size);
            tree.update(index, value);
            values[index] = value;
            for (int first = 0; first <= size; ++first) {
                for (int last = first; last <= size; ++last) {
                    const int expected = first == last ? -1
                                                       : *std::max_element(values.begin() + first,
                                                                           values.begin() + last);
                    ASSERT_EQ(tree.query(first, last), expected);
                }
            }
        }
    }
}

}
