#include <iostream>
#include <string>

#include "decoder.hpp"
#include "encoder.hpp"
#include "triplet_io.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string command;
    std::cin >> command;

    if (command == "compress") {
        std::string text;
        std::cin >> text;
        writeTriplets(std::cout, compress(text));
    } else if (command == "decompress") {
        std::cout << decompress(readTriplets(std::cin)) << '\n';
    } else {
        return 1;
    }
}
