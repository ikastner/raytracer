#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cstdio>
#include <fstream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "io/jpeg_saver.h"

TEST_CASE("JpegSaver writes a valid JPEG file that can be read back", "[io]") {
    const std::string path = "test_output_3x5.jpg";
    std::remove(path.c_str());

    Image img(3, 5);
    for (unsigned int y = 0; y < 5; ++y) {
        for (unsigned int x = 0; x < 3; ++x) {
            img.setPixel(x, y, Colour(0.9, 0.2, 0.1));
        }
    }

    const JpegSaver saver(path, 95);
    saver.save(img);

    std::ifstream file(path, std::ios::binary);
    REQUIRE(file.is_open());

    std::array<unsigned char, 3> header{};
    file.read(reinterpret_cast<char*>(header.data()), header.size());
    REQUIRE(file.gcount() == 3);
    REQUIRE(header == std::array<unsigned char, 3>{0xFF, 0xD8, 0xFF});
    file.close();

    int decodedW = 0;
    int decodedH = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &decodedW, &decodedH, &channels, 3);
    REQUIRE(pixels != nullptr);
    REQUIRE(decodedW == 3);
    REQUIRE(decodedH == 5);
    REQUIRE(pixels[0] > 180);
    REQUIRE(pixels[1] < 90);
    REQUIRE(pixels[2] < 90);

    stbi_image_free(pixels);
    std::remove(path.c_str());
}
