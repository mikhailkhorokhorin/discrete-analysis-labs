#include "bellman_ford.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <random>
#include <vector>

namespace {

constexpr long long INF = std::numeric_limits<long long>::max();

using Matrix = std::vector<std::vector<long long>>;

Matrix floydWarshall(const Graph& graph) {
    Matrix dist(graph.size(), std::vector<long long>(graph.size(), INF));
    for (std::size_t i = 0; i < graph.size(); ++i) {
        dist[i][i] = 0;
        for (const auto& [to, weight] : graph[i]) {
            dist[i][to] = weight;
        }
    }
    for (std::size_t k = 0; k < graph.size(); ++k) {
        for (std::size_t i = 0; i < graph.size(); ++i) {
            for (std::size_t j = 0; j < graph.size(); ++j) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    return dist;
}

void checkAllPairs(const Graph& graph, const Matrix& expected) {
    for (int i = 0; i < static_cast<int>(graph.size()); ++i) {
        for (int j = 0; j < static_cast<int>(graph.size()); ++j) {
            const std::optional<long long> answer =
                expected[i][j] == INF ? std::nullopt : std::optional{expected[i][j]};
            ASSERT_EQ(bellmanFord(graph, i, j), answer) << i << " -> " << j;
        }
    }
}

TEST(BellmanFordTest, EnumeratesAllThreeVertexGraphsWithSmallWeights) {
    for (int mask = 0; mask < 4096; ++mask) {
        Graph graph(3);
        int code = mask;
        for (int u = 0; u < 3; ++u) {
            for (int v = 0; v < 3; ++v) {
                if (u == v) {
                    continue;
                }
                const int digit = code % 4;
                code /= 4;
                if (digit != 0) {
                    graph[u].push_back({v, digit - 2});
                }
            }
        }
        const auto expected = floydWarshall(graph);
        if (expected[0][0] >= 0 && expected[1][1] >= 0 && expected[2][2] >= 0) {
            SCOPED_TRACE(mask);
            checkAllPairs(graph, expected);
        }
    }
}

TEST(BellmanFordTest, MatchesFloydWarshallOnRandomGraphsWithCycles) {
    std::mt19937 rng(905);
    for (int round = 0; round < 250; ++round) {
        const int n = 2 + static_cast<int>(rng() % 10);
        Graph graph(n);
        std::vector<int> potential(n);
        for (int& value : potential) {
            value = static_cast<int>(rng() % 101) - 50;
        }
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                if (u != v && rng() % 4 == 0) {
                    const int base = static_cast<int>(rng() % 10);
                    graph[u].push_back({v, base + potential[v] - potential[u]});
                }
            }
            std::shuffle(graph[u].begin(), graph[u].end(), rng);
        }
        SCOPED_TRACE(round);
        checkAllPairs(graph, floydWarshall(graph));
    }
}

TEST(BellmanFordTest, KeepsTheOnlyVertexAtZero) {
    EXPECT_EQ(bellmanFord(Graph(1), 0, 0), 0);
}

}
