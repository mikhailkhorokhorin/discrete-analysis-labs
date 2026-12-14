#include "encoder.hpp"

#include <algorithm>

#include "max_tree.hpp"
#include "suffix_array.hpp"

namespace {

std::vector<int> nearestEarlier(const std::vector<int>& suffixes, int step) {
    const int n = static_cast<int>(suffixes.size());
    std::vector<int> nearest(n, -1);
    std::vector<int> stack;
    for (int k = step > 0 ? 0 : n - 1; 0 <= k && k < n; k += step) {
        while (!stack.empty() && suffixes[stack.back()] > suffixes[k]) {
            stack.pop_back();
        }
        if (!stack.empty()) {
            nearest[k] = stack.back();
        }
        stack.push_back(k);
    }
    return nearest;
}

int commonPrefix(std::string_view text, int first, int second) {
    int length = 0;
    while (std::max(first, second) + length < static_cast<int>(text.size()) &&
           text[first + length] == text[second + length]) {
        ++length;
    }
    return length;
}

template <typename Inside>
int blockEdge(int from, int direction, Inside inside) {
    int step = 1;
    while (inside(from + direction * step)) {
        from += direction * step;
        step *= 2;
    }
    while (step > 1) {
        step /= 2;
        if (inside(from + direction * step)) {
            from += direction * step;
        }
    }
    return from;
}

}

std::vector<Triplet> compress(std::string_view text) {
    const int n = static_cast<int>(text.size());
    const std::vector<int> suffixes = buildSuffixArray(text);
    const std::vector<int> left = nearestEarlier(suffixes, 1);
    const std::vector<int> right = nearestEarlier(suffixes, -1);

    std::vector<int> rank(n);
    for (int k = 0; k < n; ++k) {
        rank[suffixes[k]] = k;
    }

    MaxTree seen(n);
    std::vector<Triplet> triplets;
    int start = 0;
    while (start < n) {
        const int r = rank[start];
        Triplet triplet;
        for (int candidate : {left[r], right[r]}) {
            if (candidate >= 0) {
                triplet.length =
                    std::max(triplet.length, commonPrefix(text, suffixes[candidate], start));
            }
        }

        if (triplet.length > 0) {
            const auto inside = [&](int k) {
                return 0 <= k && k < n &&
                       text.substr(suffixes[k], triplet.length) ==
                           text.substr(start, triplet.length);
            };
            const int first = blockEdge(r, -1, inside);
            const int last = blockEdge(r, 1, inside);
            triplet.offset = start - seen.query(first, last + 1);
        }

        const int end = start + triplet.length;
        if (end < n) {
            triplet.next = text[end];
        }
        triplets.push_back(triplet);

        for (; start <= end && start < n; ++start) {
            seen.update(rank[start], start);
        }
    }
    return triplets;
}
