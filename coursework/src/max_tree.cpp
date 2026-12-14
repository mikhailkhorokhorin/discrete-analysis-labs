#include "max_tree.hpp"

#include <algorithm>
#include <cstddef>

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
