#include "camera.h"

#include <cmath>

Camera::Camera(const Vector& position, unsigned int width, unsigned int height)
    : position_(position), width_(width), height_(height) {}

Camera Camera::fromScreen(const ScreenSpec& spec) {
    const Vector screenDirection = spec.screenCentre - spec.eye;
    const Vector forward = screenDirection.normalised();
    const Vector right = Vector(0.0, 1.0, 0.0).cross(forward).normalised();

    Camera camera(spec.eye, spec.width, spec.height);
    camera.forward_ = forward;
    camera.right_ = right;
    camera.up_ = forward.cross(right);
    camera.halfHeight_ = spec.screenWidth * static_cast<double>(spec.height)
        / static_cast<double>(spec.width) / (2.0 * screenDirection.length());
    return camera;
}

void Camera::lookAt(const Vector& target, const Vector& worldUp, double fovDegrees) {
    constexpr double kPi = 3.14159265358979323846;
    forward_ = (target - position_).normalised();
    right_ = worldUp.cross(forward_).normalised();
    up_ = forward_.cross(right_);
    halfHeight_ = std::tan((fovDegrees * kPi / 180.0) / 2.0);
}

const Vector& Camera::position() const {
    return position_;
}

Ray Camera::rayThroughCenter() const {
    const Vector direction(0.0, 0.0, 1.0);
    return Ray(position_, direction);
}

Ray Camera::rayForPixel(unsigned int x, unsigned int y) const {
    const double halfWidth = static_cast<double>(width_) / 2.0;
    const double halfHeight = static_cast<double>(height_) / 2.0;

    const double u = (static_cast<double>(x) + 0.5 - halfWidth) / halfHeight;
    const double v = (halfHeight - (static_cast<double>(y) + 0.5)) / halfHeight;

    const Vector direction = forward_ + right_ * (u * halfHeight_) + up_ * (v * halfHeight_);
    return Ray(position_, direction);
}
