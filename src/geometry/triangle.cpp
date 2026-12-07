#include "triangle.h"

#include <cmath>
#include <utility>

namespace {
constexpr double kParallelEps = 1e-8;
constexpr double kTMin = 1e-4;
} // namespace

Triangle::Triangle(const Vector& v0,
                   const Vector& v1,
                   const Vector& v2,
                   std::shared_ptr<const Material> material)
    : v0_(v0), v1_(v1), v2_(v2), material_(std::move(material)) {}

// Möller-Trumbore ray-triangle intersection (1997).
std::optional<HitInfo> Triangle::isHitBy(const Ray& ray) const {
    const Vector edge1 = v1_ - v0_;
    const Vector edge2 = v2_ - v0_;
    const Vector h = ray.direction().cross(edge2);
    const double det = edge1.dot(h);

    if (std::abs(det) < kParallelEps) {
        return std::nullopt;
    }

    const double invDet = 1.0 / det;
    const Vector s = ray.origin() - v0_;
    const double u = invDet * s.dot(h);
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    const Vector q = s.cross(edge1);
    const double v = invDet * ray.direction().dot(q);
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    const double t = invDet * edge2.dot(q);
    if (t <= kTMin) {
        return std::nullopt;
    }

    const Vector rawNormal = edge1.cross(edge2).normalised();
    const Vector hitNormal = ray.direction().dot(rawNormal) > 0.0 ? rawNormal * -1.0 : rawNormal;
    return HitInfo{t, ray.at(t), hitNormal, material_.get()};
}
