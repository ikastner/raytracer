#pragma once

#include <vector>

#include "geometry/shape.h"
#include "geometry/triangle.h"

class Mesh : public Shape {
private:
    std::vector<Triangle> triangles_;

public:
    explicit Mesh(const std::vector<Triangle>& triangles);

    // Returns a HitInfo with t > 1e-4 and a unit-length normal, or std::nullopt if missed.
    [[nodiscard]] std::optional<HitInfo> isHitBy(const Ray& ray) const override;
};
