#include "image.h"

#include <stdexcept>

Image::Image(unsigned int width, unsigned int height)
    : width_(width), height_(height), pixels_(width * height) {}

unsigned int Image::getWidth() const {
    return width_;
}

unsigned int Image::getHeight() const {
    return height_;
}

std::size_t Image::index(unsigned int x, unsigned int y) const {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Image pixel coordinates out of bounds");
    }
    return static_cast<std::size_t>(y) * width_ + x;
}

void Image::setPixel(unsigned int x, unsigned int y, const Colour& colour) {
    pixels_[index(x, y)] = colour;
}

const Colour& Image::pixelAt(unsigned int x, unsigned int y) const {
    return pixels_[index(x, y)];
}
