#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <ratio>
#include <string>
#include <string_view>
#include <vector>

#include "decoder.hpp"
#include "encoder.hpp"

namespace {

using Clock = std::chrono::steady_clock;
using Duration = std::chrono::duration<double, std::micro>;

constexpr std::size_t RUNS = 5;
constexpr std::size_t NAIVE_LIMIT = 50000;

using Timings = std::array<double, RUNS>;

std::vector<Triplet> naiveCompress(std::string_view text) {
    const int n = static_cast<int>(text.size());
    std::vector<Triplet> triplets;
    int start = 0;
    while (start < n) {
        Triplet triplet;
        for (int source = start - 1; source >= 0; --source) {
            int length = 0;
            while (start + length < n && text[source + length] == text[start + length]) {
                ++length;
            }
            if (length > triplet.length) {
                triplet.offset = start - source;
                triplet.length = length;
            }
        }

        const int end = start + triplet.length;
        if (end < n) {
            triplet.next = text[end];
        }
        triplets.push_back(triplet);
        start = end + 1;
    }
    return triplets;
}

double median(Timings timings) {
    std::ranges::sort(timings);
    return timings[RUNS / 2];
}

template <typename Action>
double measure(Action action) {
    Timings times{};
    for (double& time : times) {
        const auto start = Clock::now();
        action();
        time = Duration(Clock::now() - start).count();
    }
    return median(times);
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << std::fixed << std::setprecision(1);

    std::string command;
    std::string text;
    std::cin >> command >> text;
    if (command != "compress") {
        return 1;
    }

    std::vector<Triplet> triplets;
    std::string restored;
    const double compressTime = measure([&] { triplets = compress(text); });
    const double decompressTime = measure([&] { restored = decompress(triplets); });

    std::cout << "Triplets: " << triplets.size() << '\n';
    std::cout << "Compress time: " << compressTime << "us\n";
    std::cout << "Decompress time: " << decompressTime << "us\n";

    bool equal = restored == text;
    if (text.size() <= NAIVE_LIMIT) {
        std::vector<Triplet> naive;
        std::cout << "Naive compress time: " << measure([&] { naive = naiveCompress(text); })
                  << "us\n";
        equal = equal && naive == triplets;
    }
    std::cout << "Results equal: " << (equal ? "yes" : "no") << '\n';
    return equal ? 0 : 1;
}
