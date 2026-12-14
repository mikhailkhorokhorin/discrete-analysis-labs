#include "decoder.hpp"

#include <cstddef>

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
