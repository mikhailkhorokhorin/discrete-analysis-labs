#pragma once

#include <vector>

using Matrix = std::vector<std::vector<long long>>;

struct PathResult {
    long long penalty = 0;
    std::vector<int> columns;
};

int cheapestColumn(const std::vector<long long>& row, int left, int right);
PathResult findMinPath(Matrix dp);
