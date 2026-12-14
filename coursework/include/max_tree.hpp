#pragma once

#include <vector>

class MaxTree {
public:
    explicit MaxTree(int size);

    void update(int index, int value);
    int query(int first, int last) const;

private:
    int size_;
    std::vector<int> tree_;
};
