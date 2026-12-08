#pragma once

#include "material/material.h"

class LambertShader : public Material
{
private:
    Colour colour_;
    double reflectivity_ = 0.0;

public:
    explicit LambertShader(const Colour &colour, double reflectivity = 0.0);

    [[nodiscard]] Colour shade(const HitInfo &hit, const Light &light) const override;
    [[nodiscard]] double reflectivity() const override;
};
