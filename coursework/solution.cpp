#include <algorithm>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

struct Triplet {
    int offset = 0;
    int length = 0;
    std::optional<char> next;

    bool operator==(const Triplet& other) const = default;
};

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

class MaxTree {
public:
    explicit MaxTree(int size);

    void update(int index, int value);
    int query(int first, int last) const;

private:
    int size_;
    std::vector<int> tree_;
};

MaxTree::MaxTree(int size) : size_(size), tree_(2 * static_cast<std::size_t>(size), -1) {
}

void MaxTree::update(int index, int value) {
    for (index += size_; index > 0; index /= 2) {
        tree_[index] = std::max(tree_[index], value);
    }
}

int MaxTree::query(int first, int last) const {
    int result = -1;
    for (first += size_, last += size_; first < last; first /= 2, last /= 2) {
        if (first % 2 == 1) {
            result = std::max(result, tree_[first++]);
        }
        if (last % 2 == 1) {
            result = std::max(result, tree_[--last]);
        }
    }
    return result;
}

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

std::string decompress(const std::vector<Triplet>& triplets) {
    std::string text;
    for (const auto& [offset, length, next] : triplets) {
        const std::size_t source = text.size() - offset;
        for (int k = 0; k < length; ++k) {
            text.push_back(text[source + k]);
        }
        if (next) {
            text.push_back(*next);
        }
    }
    return text;
}

std::vector<Triplet> readTriplets(std::istream& input) {
    std::vector<Triplet> triplets;
    Triplet triplet;
    while (input >> triplet.offset >> triplet.length) {
        triplet.next.reset();
        input >> std::ws;
        const int letter = input.peek();
        if (letter >= 'a' && letter <= 'z') {
            triplet.next = static_cast<char>(input.get());
        }
        triplets.push_back(triplet);
    }
    return triplets;
}

void writeTriplets(std::ostream& output, const std::vector<Triplet>& triplets) {
    for (const auto& [offset, length, next] : triplets) {
        output << offset << ' ' << length;
        if (next) {
            output << ' ' << *next;
        }
        output << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string command;
    std::cin >> command;

    if (command == "compress") {
        std::string text;
        std::cin >> text;
        writeTriplets(std::cout, compress(text));
    } else if (command == "decompress") {
        std::cout << decompress(readTriplets(std::cin)) << '\n';
    } else {
        return 1;
    }
}
