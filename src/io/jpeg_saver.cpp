#include "jpeg_saver.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

namespace {
unsigned char toByte(double channel) {
    const double clamped = std::clamp(channel, 0.0, 1.0);
    return static_cast<unsigned char>(std::round(clamped * 255.0));
}
} // namespace

JpegSaver::JpegSaver(const std::string& filename, int quality)
    : filename_(filename), quality_(quality) {}

void JpegSaver::save(const Image& img) const {
    const unsigned int width = img.getWidth();
    const unsigned int height = img.getHeight();
    std::vector<unsigned char> buffer(width * height * 3);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const Colour& c = img.pixelAt(x, y);
            const std::size_t idx = 3 * (y * width + x);
            buffer[idx + 0] = toByte(c.get_r());
            buffer[idx + 1] = toByte(c.get_g());
            buffer[idx + 2] = toByte(c.get_b());
        }
    }

    const int ok = stbi_write_jpg(
        filename_.c_str(),
        static_cast<int>(width),
        static_cast<int>(height),
        3,
        buffer.data(),
        quality_
    );
    if (ok == 0) {
        throw std::runtime_error("JPEG encode error: failed to write " + filename_);
    }
}
