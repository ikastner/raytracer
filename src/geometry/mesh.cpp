#include "mesh.h"

Mesh::Mesh(const std::vector<Triangle>& triangles) : triangles_(triangles) {}

std::optional<HitInfo> Mesh::isHitBy(const Ray& ray) const {
    std::optional<HitInfo> closest;
    for (const auto& triangle : triangles_) {
        const auto hit = triangle.isHitBy(ray);
        if (hit.has_value() && (!closest.has_value() || hit->t < closest->t)) {
            closest = hit;
        }
    }
    return closest;
}
