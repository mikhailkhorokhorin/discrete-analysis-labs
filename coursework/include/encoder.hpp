#pragma once

#include <string_view>
#include <vector>

#include "triplet.hpp"

std::vector<Triplet> compress(std::string_view text);
