#include "ordering.hpp"

#include <charconv>
#include <cstddef>
#include <istream>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include "topological_sort.hpp"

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
