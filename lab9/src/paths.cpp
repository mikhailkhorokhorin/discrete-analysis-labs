#include "paths.hpp"

#include <istream>
#include <ostream>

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

void writeDistance(std::ostream& output, std::optional<long long> distance) {
    if (distance) {
        output << *distance << '\n';
    } else {
        output << "No solution\n";
    }
}
