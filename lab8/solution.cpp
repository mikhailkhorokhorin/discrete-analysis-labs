#include <charconv>
#include <cstddef>
#include <exception>
#include <functional>
#include <iosfwd>
#include <iostream>
#include <istream>
#include <optional>
#include <ostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

using Order = std::vector<std::size_t>;

struct Constraint {
    std::size_t before = 0;
    std::size_t after = 0;
};

std::optional<Order> topologicalSort(std::size_t count, const std::vector<Constraint>& constraints);

std::string formatOrder(const Order& order);
void runOrdering(std::istream& input, std::ostream& output);

std::optional<Order> topologicalSort(std::size_t count,
                                     const std::vector<Constraint>& constraints) {
    std::vector<std::vector<std::size_t>> next(count + 1);
    std::vector<std::size_t> indegree(count + 1, 0);
    for (const Constraint& constraint : constraints) {
        next[constraint.before].push_back(constraint.after);
        ++indegree[constraint.after];
    }

    std::priority_queue<std::size_t, std::vector<std::size_t>, std::greater<>> ready;
    for (std::size_t object = 1; object <= count; ++object) {
        if (indegree[object] == 0) {
            ready.push(object);
        }
    }

    Order order;
    order.reserve(count);
    while (!ready.empty()) {
        const std::size_t object = ready.top();
        ready.pop();
        order.push_back(object);
        for (const std::size_t target : next[object]) {
            if (--indegree[target] == 0) {
                ready.push(target);
            }
        }
    }
    if (order.size() != count) {
        return std::nullopt;
    }
    return order;
}

namespace {

std::size_t readNumber(std::istream& input) {
    std::string token;
    if (!(input >> token)) {
        throw std::invalid_argument("unexpected end of input");
    }
    std::size_t value = 0;
    const auto [end, error] = std::from_chars(token.data(), token.data() + token.size(), value);
    if (error != std::errc{} || end != token.data() + token.size()) {
        throw std::invalid_argument("invalid number '" + token + "'");
    }
    return value;
}

std::size_t readObject(std::istream& input, std::size_t count) {
    const std::size_t object = readNumber(input);
    if (object == 0 || object > count) {
        throw std::invalid_argument("object " + std::to_string(object) + " is out of range");
    }
    return object;
}

}

std::string formatOrder(const Order& order) {
    std::string result;
    for (const std::size_t object : order) {
        if (!result.empty()) {
            result += ' ';
        }
        result += std::to_string(object);
    }
    return result;
}

void runOrdering(std::istream& input, std::ostream& output) {
    const std::size_t count = readNumber(input);
    const std::size_t total = readNumber(input);
    std::vector<Constraint> constraints;
    for (std::size_t index = 0; index < total; ++index) {
        const std::size_t before = readObject(input, count);
        const std::size_t after = readObject(input, count);
        constraints.push_back(Constraint{.before = before, .after = after});
    }

    const std::optional<Order> order = topologicalSort(count, constraints);
    if (!order) {
        output << "-1\n";
        return;
    }
    output << formatOrder(*order) << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    try {
        runOrdering(std::cin, std::cout);
    } catch (const std::exception& error) {
        std::cerr << "ERROR: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
