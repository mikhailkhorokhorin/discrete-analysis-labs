#pragma once

#include <optional>

struct Triplet {
    int offset = 0;
    int length = 0;
    std::optional<char> next;

    bool operator==(const Triplet& other) const = default;
};
