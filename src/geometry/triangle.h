#pragma once

#include <memory>

#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Triangle : public Shape {
private:
    Vector v0_;
    Vector v1_;
    Vector v2_;
    std::shared_ptr<const Material> material_;

public:
    Triangle(const Vector& v0,
             const Vector& v1,
             const Vector& v2,
             std::shared_ptr<const Material> material = nullptr);

    [[nodiscard]] std::optional<HitInfo> isHitBy(const Ray& ray) const override;
};
