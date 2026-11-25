#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <optional>
#include <ratio>
#include <vector>

#include "topological_sort.hpp"

namespace {

using Clock = std::chrono::steady_clock;
using Duration = std::chrono::duration<double, std::micro>;

constexpr std::size_t RUNS = 5;
constexpr std::size_t NAIVE_LIMIT = 10000;

using Timings = std::array<double, RUNS>;

double elapsedSince(Clock::time_point start) {
    return Duration(Clock::now() - start).count();
}

double median(Timings timings) {
    std::ranges::sort(timings);
    return timings[RUNS / 2];
}

std::optional<Order> naiveSort(std::size_t count, const std::vector<Constraint>& constraints) {
    std::vector<std::vector<std::size_t>> targets(count + 1);
    std::vector<std::size_t> indegree(count + 1, 0);
    for (const Constraint& constraint : constraints) {
        targets[constraint.before].push_back(constraint.after);
        ++indegree[constraint.after];
    }
    std::vector<bool> placed(count + 1, false);
    std::vector<std::size_t> order;
    order.reserve(count);
    for (std::size_t step = 0; step < count; ++step) {
        std::size_t chosen = 0;
        for (std::size_t object = 1; object <= count && chosen == 0; ++object) {
            if (!placed[object] && indegree[object] == 0) {
                chosen = object;
            }
        }
        if (chosen == 0) {
            return std::nullopt;
        }
        placed[chosen] = true;
        order.push_back(chosen);
        for (const std::size_t target : targets[chosen]) {
            --indegree[target];
        }
    }
    return order;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(1);

    std::size_t count = 0;
    std::size_t total = 0;
    std::cin >> count >> total;
    std::vector<Constraint> constraints(total);
    for (Constraint& constraint : constraints) {
        std::cin >> constraint.before >> constraint.after;
    }

    Timings heapTimes{};
    std::optional<Order> heap;
    for (double& time : heapTimes) {
        const auto start = Clock::now();
        heap = topologicalSort(count, constraints);
        time = elapsedSince(start);
    }

    std::cout << "Heap greedy time: " << median(heapTimes) << "us\n";
    std::cout << "Order found: " << (heap ? "yes" : "no") << "\n";

    if (count > NAIVE_LIMIT) {
        std::cout << "Naive greedy skipped: input is too large\n";
        return 0;
    }

    Timings naiveTimes{};
    std::optional<Order> naive;
    for (double& time : naiveTimes) {
        const auto start = Clock::now();
        naive = naiveSort(count, constraints);
        time = elapsedSince(start);
    }

    const bool equal = heap == naive;
    std::cout << "Naive greedy time: " << median(naiveTimes) << "us\n";
    std::cout << "Results equal: " << (equal ? "yes" : "no") << "\n";
    return equal ? 0 : 1;
}
