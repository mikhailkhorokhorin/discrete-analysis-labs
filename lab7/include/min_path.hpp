#pragma once

#include <string>
#include <string_view>
#include <vector>

using Matrix = std::vector<std::vector<std::string>>;

struct PathResult {
    std::string penalty;
    std::vector<int> columns;
};

bool lessPenalty(std::string_view a, std::string_view b);
std::string addPenalties(std::string_view a, std::string_view b);
PathResult findMinPath(Matrix dp);
