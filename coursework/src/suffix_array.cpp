#include "suffix_array.hpp"

#include <numeric>

namespace {

constexpr int LETTER_CLASSES = 257;

void sortByClass(std::vector<int>& order, const std::vector<int>& classes, int classCount,
                 std::vector<int>& buffer) {
    std::vector<int> start(classCount + 1);
    for (int suffix : order) {
        ++start[classes[suffix] + 1];
    }
    std::partial_sum(start.begin(), start.end(), start.begin());

    for (int suffix : order) {
        buffer[start[classes[suffix]]++] = suffix;
    }
    order.swap(buffer);
}

int renumber(const std::vector<int>& order, std::vector<int>& classes, int shift,
             std::vector<int>& buffer) {
    const int n = static_cast<int>(order.size());
    const auto second = [&](int suffix) {
        return classes[suffix + shift < n ? suffix + shift : suffix + shift - n];
    };

    buffer[order[0]] = 0;
    for (int k = 1; k < n; ++k) {
        const int previous = order[k - 1];
        const int current = order[k];
        const bool differs =
            classes[previous] != classes[current] || second(previous) != second(current);
        buffer[current] = buffer[previous] + (differs ? 1 : 0);
    }
    classes.swap(buffer);
    return classes[order[n - 1]] + 1;
}

}

std::vector<int> buildSuffixArray(std::string_view text) {
    const int n = static_cast<int>(text.size()) + 1;

    std::vector<int> classes(n);
    for (int i = 0; i + 1 < n; ++i) {
        classes[i] = static_cast<unsigned char>(text[i]) + 1;
    }

    std::vector<int> order(n);
    std::vector<int> buffer(n);
    std::iota(order.begin(), order.end(), 0);
    sortByClass(order, classes, LETTER_CLASSES, buffer);
    int classCount = renumber(order, classes, 0, buffer);

    for (int shift = 1; classCount < n; shift *= 2) {
        for (int& suffix : order) {
            suffix = suffix >= shift ? suffix - shift : suffix - shift + n;
        }
        sortByClass(order, classes, classCount, buffer);
        classCount = renumber(order, classes, shift, buffer);
    }

    order.erase(order.begin());
    return order;
}
