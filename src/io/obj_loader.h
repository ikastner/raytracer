#pragma once

#include <array>
#include <iosfwd>
#include <vector>

#include "math/vector.h"

class ObjLoader {
public:
    // Returns triangle vertex triples read from OBJ vertices and triangular faces.
    [[nodiscard]] std::vector<std::array<Vector, 3>> load(std::istream& input) const;
};
