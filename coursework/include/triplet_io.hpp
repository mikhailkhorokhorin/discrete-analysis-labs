#pragma once

#include <iosfwd>
#include <vector>

#include "triplet.hpp"

std::vector<Triplet> readTriplets(std::istream& input);
void writeTriplets(std::ostream& output, const std::vector<Triplet>& triplets);
