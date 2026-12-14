#include <cstddef>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <vector>

struct Edge {
    int to = 0;
    int weight = 0;
};

using Graph = std::vector<std::vector<Edge>>;

struct Problem {
    Graph graph;
    int start = 0;
    int finish = 0;
};

std::optional<Problem> readProblem(std::istream& input) {
    int n = 0;
    int m = 0;
    int start = 0;
    int finish = 0;
    input >> n >> m >> start >> finish;

    const auto isVertex = [n](int v) {
        return 1 <= v && v <= n;
    };
    if (!input || m < 0 || !isVertex(start) || !isVertex(finish)) {
        return std::nullopt;
    }

    Problem problem{Graph(n), start - 1, finish - 1};
    for (int i = 0; i < m; ++i) {
        int from = 0;
        int to = 0;
        int weight = 0;
        input >> from >> to >> weight;
        if (!input || !isVertex(from) || !isVertex(to)) {
            return std::nullopt;
        }
        problem.graph[from - 1].push_back({to - 1, weight});
    }
    return problem;
}

std::optional<long long> bellmanFord(const Graph& graph, int start, int finish) {
    const int n = static_cast<int>(graph.size());
    const long long infinity = std::numeric_limits<long long>::max();

    std::vector<long long> distance(n, infinity);
    std::vector<bool> queued(n);
    std::queue<int> changed;

    distance[start] = 0;
    changed.push(start);
    queued[start] = true;

    for (int pass = 1; pass < n && !changed.empty(); ++pass) {
        for (std::size_t count = changed.size(); count > 0; --count) {
            const int from = changed.front();
            changed.pop();
            queued[from] = false;

            for (const auto& [to, weight] : graph[from]) {
                if (distance[from] + weight < distance[to]) {
                    distance[to] = distance[from] + weight;
                    if (!queued[to]) {
                        changed.push(to);
                        queued[to] = true;
                    }
                }
            }
        }
    }

    if (distance[finish] == infinity) {
        return std::nullopt;
    }
    return distance[finish];
}

void writeDistance(std::ostream& output, std::optional<long long> distance) {
    if (distance) {
        output << *distance << '\n';
    } else {
        output << "No solution\n";
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    const auto problem = readProblem(std::cin);
    if (!problem) {
        return 1;
    }

    writeDistance(std::cout, bellmanFord(problem->graph, problem->start, problem->finish));
}
