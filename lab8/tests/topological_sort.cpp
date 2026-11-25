#include "topological_sort.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <numeric>
#include <optional>
#include <random>
#include <vector>

namespace {

bool satisfies(const std::vector<Constraint>& constraints, const Order& order) {
    std::vector<std::size_t> position(order.size() + 1);
    for (std::size_t index = 0; index < order.size(); ++index) {
        position[order[index]] = index;
    }
    return std::ranges::all_of(constraints, [&position](const Constraint& constraint) {
        return position[constraint.before] < position[constraint.after];
    });
}

std::optional<Order> bruteForce(std::size_t count, const std::vector<Constraint>& constraints) {
    Order order(count);
    std::iota(order.begin(), order.end(), 1);
    do {
        if (satisfies(constraints, order)) {
            return order;
        }
    } while (std::ranges::next_permutation(order).found);
    return std::nullopt;
}

TEST(TopologicalSortTest, SolvesStatementExample) {
    const std::vector<Constraint> constraints = {{1, 2}, {2, 3}};
    EXPECT_EQ(topologicalSort(3, constraints), (Order{1, 2, 3}));
}

TEST(TopologicalSortTest, KeepsNaturalOrderWithoutConstraints) {
    EXPECT_EQ(topologicalSort(4, {}), (Order{1, 2, 3, 4}));
    EXPECT_EQ(topologicalSort(1, {}), (Order{1}));
    EXPECT_EQ(topologicalSort(0, {}), Order{});
}

TEST(TopologicalSortTest, ReturnsLexicographicallySmallestOrder) {
    const std::vector<Constraint> constraints = {{3, 1}};
    EXPECT_EQ(topologicalSort(3, constraints), (Order{2, 3, 1}));
    const std::vector<Constraint> reversed = {{4, 3}, {3, 2}, {2, 1}};
    EXPECT_EQ(topologicalSort(4, reversed), (Order{4, 3, 2, 1}));
}

TEST(TopologicalSortTest, AcceptsDuplicateConstraints) {
    const std::vector<Constraint> constraints = {{2, 1}, {2, 1}, {2, 1}};
    EXPECT_EQ(topologicalSort(2, constraints), (Order{2, 1}));
}

TEST(TopologicalSortTest, DetectsCycles) {
    const std::vector<Constraint> cycle = {{1, 2}, {2, 3}, {3, 1}};
    EXPECT_FALSE(topologicalSort(3, cycle).has_value());
    const std::vector<Constraint> loop = {{2, 2}};
    EXPECT_FALSE(topologicalSort(3, loop).has_value());
    const std::vector<Constraint> pair = {{1, 2}, {2, 1}, {3, 4}};
    EXPECT_FALSE(topologicalSort(4, pair).has_value());
}

TEST(TopologicalSortTest, HandlesLongChainsWithoutRecursion) {
    const std::size_t count = 200000;
    std::vector<Constraint> constraints;
    Order expected;
    for (std::size_t object = count; object > 1; --object) {
        constraints.push_back(Constraint{.before = object, .after = object - 1});
        expected.push_back(object);
    }
    expected.push_back(1);
    EXPECT_EQ(topologicalSort(count, constraints), expected);
}

TEST(TopologicalSortTest, MatchesBruteForceOnRandomGraphs) {
    std::mt19937 generator(7);
    std::uniform_int_distribution<std::size_t> countDistribution(1, 7);
    for (int round = 0; round < 1000; ++round) {
        const std::size_t count = countDistribution(generator);
        std::uniform_int_distribution<std::size_t> objectDistribution(1, count);
        std::uniform_int_distribution<std::size_t> totalDistribution(0, count + 2);
        std::vector<Constraint> constraints(totalDistribution(generator));
        for (Constraint& constraint : constraints) {
            constraint = Constraint{.before = objectDistribution(generator),
                                    .after = objectDistribution(generator)};
        }
        ASSERT_EQ(topologicalSort(count, constraints), bruteForce(count, constraints));
    }
}

}
