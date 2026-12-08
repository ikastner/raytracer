#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "colour/colour.h"
#include "geometry/hit_info.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "light/light.h"

class Scene
{
private:
    std::vector<std::unique_ptr<Shape>> shapes_;
    Light light_;
    Colour background_;
    double ambient_ = 0.0;
    unsigned int maxReflections_ = 0;
    // Ambient + diffuse colour at a hit point, in shadow or not, with no reflection.
    [[nodiscard]] Colour shadeLocally(const HitInfo &hit) const;

public:
    explicit Scene(const Light &light,
                   const Colour &background = Colour(0.0, 0.0, 0.0),
                   double ambient = 0.0);

    void addShape(std::unique_ptr<Shape> shape);

    // Maximum number of mirror bounces per pixel (0 disables reflections).
    void setMaxReflections(unsigned int maxReflections);

    // Returns the closest intersection (smallest t > 1e-4) across all shapes, or std::nullopt.
    [[nodiscard]] std::optional<HitInfo> nearestHit(const Ray &ray) const;

    // Traces a ray and returns the pixel colour; depth counts the bounces already made.
    [[nodiscard]] Colour trace(const Ray &ray, unsigned int depth = 0) const;
};
