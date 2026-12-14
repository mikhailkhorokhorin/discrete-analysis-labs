#include "triplet_io.hpp"

#include <istream>
#include <ostream>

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
