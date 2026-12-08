#pragma once

#include "geometry/ray.h"
#include "math/vector.h"

struct ScreenSpec {
    Vector eye;
    Vector screenCentre;
    double screenWidth = 1.0;
    unsigned int width = 1;
    unsigned int height = 1;
};

class Camera {
private:
    Vector position_;
    Vector forward_{0.0, 0.0, 1.0};
    Vector right_{1.0, 0.0, 0.0};
    Vector up_{0.0, 1.0, 0.0};
    double halfHeight_ = 1.0;
    unsigned int width_ = 1;
    unsigned int height_ = 1;

public:
    explicit Camera(const Vector& position, unsigned int width = 1, unsigned int height = 1);

    // Creates a camera positioned at eye looking through a virtual screen centred at screenCentre.
    [[nodiscard]] static Camera fromScreen(const ScreenSpec& spec);

    // Orients the camera toward target with a vertical field of view in degrees.
    void lookAt(const Vector& target, const Vector& worldUp, double fovDegrees);

    [[nodiscard]] const Vector& position() const;

    // Returns a ray starting at the camera position pointing along +Z.
    [[nodiscard]] Ray rayThroughCenter() const;

    // Returns a ray from the camera through pixel (x, y) on the viewport.
    [[nodiscard]] Ray rayForPixel(unsigned int x, unsigned int y) const;
};
