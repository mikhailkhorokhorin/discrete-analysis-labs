#pragma once

#include <iosfwd>

#include "min_path.hpp"

Matrix readMatrix(std::istream& input);
void writePath(std::ostream& output, const PathResult& result);
