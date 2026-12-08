#include "lambert_shader.h"

#include <algorithm>

LambertShader::LambertShader(const Colour &colour, double reflectivity)
    : colour_(colour), reflectivity_(std::clamp(reflectivity, 0.0, 1.0)) {}

Colour LambertShader::shade(const HitInfo &hit, const Light &light) const
{
    const double intensity = std::max(0.0, hit.normal.dot(light.direction()));
    return (colour_ * light.colour()) * intensity;
}

double LambertShader::reflectivity() const
{
    return reflectivity_;
}
