#pragma once

#include <vector>

using Matrix = std::vector<std::vector<unsigned long long>>;

struct PathResult {
    unsigned long long penalty;
    std::vector<int> columns;
};

PathResult findMinPath(Matrix dp);
