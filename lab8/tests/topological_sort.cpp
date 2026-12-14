#include "topological_sort.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>

namespace {

using Pairs = std::vector<std::pair<int, int>>;

Graph makeGraph(int n, const Pairs& pairs) {
    Graph graph(n);
    for (const auto& [before, after] : pairs) {
        graph[before - 1].push_back(after - 1);
    }
    return graph;
}

std::optional<Order> sortPairs(int n, const Pairs& pairs) {
    return topologicalSort(makeGraph(n, pairs));
}

bool satisfies(const Graph& graph, const Order& order) {
    std::vector<int> position(order.size());
    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
        position[order[i]] = i;
    }
    for (int from = 0; from < static_cast<int>(graph.size()); ++from) {
        for (int to : graph[from]) {
            if (position[from] >= position[to]) {
                return false;
            }
        }
    }
    return true;
}

std::optional<Order> bruteForce(const Graph& graph) {
    Order order(graph.size());
    std::iota(order.begin(), order.end(), 0);
    do {
        if (satisfies(graph, order)) {
            return order;
        }
    } while (std::ranges::next_permutation(order).found);
    return std::nullopt;
}

TEST(TopologicalSortTest, SolvesStatementExample) {
    EXPECT_EQ(sortPairs(3, {{1, 2}, {2, 3}}), (Order{0, 1, 2}));
}

TEST(TopologicalSortTest, KeepsNaturalOrderWithoutConstraints) {
    EXPECT_EQ(sortPairs(4, {}), (Order{0, 1, 2, 3}));
    EXPECT_EQ(sortPairs(1, {}), (Order{0}));
    EXPECT_EQ(sortPairs(0, {}), Order{});
}

TEST(TopologicalSortTest, TakesTheSmallestReadyObject) {
    EXPECT_EQ(sortPairs(3, {{3, 1}}), (Order{1, 2, 0}));
    EXPECT_EQ(sortPairs(4, {{4, 3}, {3, 2}, {2, 1}}), (Order{3, 2, 1, 0}));
}

TEST(TopologicalSortTest, AcceptsDuplicateConstraints) {
    EXPECT_EQ(sortPairs(2, {{2, 1}, {2, 1}, {2, 1}}), (Order{1, 0}));
}

TEST(TopologicalSortTest, DetectsCycles) {
    EXPECT_FALSE(sortPairs(3, {{1, 2}, {2, 3}, {3, 1}}));
    EXPECT_FALSE(sortPairs(3, {{2, 2}}));
    EXPECT_FALSE(sortPairs(4, {{1, 2}, {2, 1}, {3, 4}}));
}

TEST(TopologicalSortTest, HandlesLongChainsWithoutRecursion) {
    const int n = 200000;
    Graph graph(n);
    Order expected;
    for (int v = n - 1; v > 0; --v) {
        graph[v].push_back(v - 1);
        expected.push_back(v);
    }
    expected.push_back(0);
    EXPECT_EQ(topologicalSort(graph), expected);
}

TEST(TopologicalSortTest, MatchesBruteForceOnRandomGraphs) {
    std::mt19937 generator(7);
    std::uniform_int_distribution<int> size(1, 7);
    for (int round = 0; round < 1000; ++round) {
        const int n = size(generator);
        std::uniform_int_distribution<int> vertex(0, n - 1);
        std::uniform_int_distribution<int> edges(0, n + 2);
        Graph graph(n);
        for (int i = edges(generator); i > 0; --i) {
            graph[vertex(generator)].push_back(vertex(generator));
        }
        ASSERT_EQ(topologicalSort(graph), bruteForce(graph));
    }
}

}
