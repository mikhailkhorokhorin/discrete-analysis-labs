#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <ratio>
#include <vector>

#include "bellman_ford.hpp"
#include "paths.hpp"

namespace {

using Clock = std::chrono::steady_clock;
using Duration = std::chrono::duration<double, std::micro>;
using Distance = std::optional<long long>;
using SolveFunction = Distance (*)(const Problem&);

constexpr std::size_t RUNS = 5;
constexpr std::size_t FULL_SCAN_LIMIT = 5000;
constexpr std::size_t SIMPLE_PATH_LIMIT = 9;

using Timings = std::array<double, RUNS>;

Distance queueSearch(const Problem& problem) {
    return bellmanFord(problem.graph, problem.start, problem.finish);
}

Distance fullScans(const Problem& problem) {
    const int n = static_cast<int>(problem.graph.size());
    const long long infinity = std::numeric_limits<long long>::max();
    std::vector<long long> distance(n, infinity);
    distance[problem.start] = 0;

    for (int pass = 1; pass < n; ++pass) {
        bool changed = false;
        for (int from = 0; from < n; ++from) {
            if (distance[from] == infinity) {
                continue;
            }
            for (const auto& [to, weight] : problem.graph[from]) {
                if (distance[from] + weight < distance[to]) {
                    distance[to] = distance[from] + weight;
                    changed = true;
                }
            }
        }
        if (!changed) {
            break;
        }
    }

    if (distance[problem.finish] == infinity) {
        return std::nullopt;
    }
    return distance[problem.finish];
}

void visitPaths(const Problem& problem, int from, long long length, std::vector<bool>& used,
                Distance& best) {
    if (from == problem.finish) {
        best = std::min(best.value_or(length), length);
        return;
    }

    used[from] = true;
    for (const auto& [to, weight] : problem.graph[from]) {
        if (!used[to]) {
            visitPaths(problem, to, length + weight, used, best);
        }
    }
    used[from] = false;
}

Distance simplePaths(const Problem& problem) {
    std::vector<bool> used(problem.graph.size());
    Distance best;
    visitPaths(problem, problem.start, 0, used, best);
    return best;
}

double median(Timings timings) {
    std::ranges::sort(timings);
    return timings[RUNS / 2];
}

Distance measure(const char* name, SolveFunction solve, const Problem& problem) {
    Timings times{};
    Distance result;
    for (double& time : times) {
        const auto start = Clock::now();
        result = solve(problem);
        time = Duration(Clock::now() - start).count();
    }
    std::cout << name << " time: " << median(times) << "us\n";
    return result;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(1);

    const auto problem = readProblem(std::cin);
    if (!problem) {
        return 1;
    }

    const Distance answer = measure("Queue passes", queueSearch, *problem);
    std::cout << "Distance: ";
    writeDistance(std::cout, answer);

    if (problem->graph.size() > FULL_SCAN_LIMIT) {
        std::cout << "Full scans skipped: input is too large\n";
        return 0;
    }

    bool equal = measure("Full scans", fullScans, *problem) == answer;
    if (problem->graph.size() <= SIMPLE_PATH_LIMIT) {
        equal = equal && measure("Simple paths", simplePaths, *problem) == answer;
    }
    std::cout << "Results equal: " << (equal ? "yes" : "no") << '\n';
    return equal ? 0 : 1;
}
