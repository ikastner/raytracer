> **Section:** NEW | **Page 32/43:** Reference files | **URL:** https://learn.glassworks.tech/raytracer/from-pixel-to-image/reference-files

# Reference files

> **TL;DR**
> These are the files at the end of the [step by step](/raytracer/from-pixel-to-image/step-by-step), from our own run. Use them to compare with your project, or to get unstuck. We built them in the dev container, with no warnings: 27 tests pass, `make run` prints `image.png`, and the picture is a red disc on black.

Your AI will choose different names, and split the tests differently. That's fine, as long as you can explain every line, and your tests use the same numbers. Copying these files gets you working code, not an understanding of it.

To use them, put each file at the path in its title, from the root of your project, then run `make test` in the container. The files from [the pinhole spike](/raytracer/the-pinhole-spike/reference-files) that aren't on this page haven't changed: Vector, Colour, Ray, Sphere, `trace` and the test helpers.

## The numbers

Every camera case uses the spike's eye, (0, 0, −1), and screen centre, (0, 0, 0), unless the row says otherwise. On a screen 5 wide with an image 5 wide, a pixel is 1 across, so every value below is a whole number or a half, exact in a double.

| What | Case | Expected | Worked out |
| --- | --- | --- | --- |
| Image | 5 × 3 | width 5, height 3, every pixel black | Stored |
| Image | 5 × 3, pixel (4, 0) set to red | (4, 0) red, the 14 others black | Stored, at index 0 × 5 + 4 = 4 |
| Camera | 1 × 1, screen width 2 | ray from (0, 0, −1), direction (0, 0, 1) | The spike's test: x = (0 + 0.5 − 0.5) × 2 = 0 |
| Camera | eye (1, 2, −1), screen centre (4, 6, −1), 1 × 1 | ray from (1, 2, −1), direction (3, 4, 0) | The spike's test, the 3-4-5 triangle |
| Camera | 5 × 3, pixel (2, 1) | direction (0, 0, 1) | x = (2.5 − 2.5) × 1 = 0, y = (1.5 − 1 − 0.5) × 1 = 0 |
| Camera | 5 × 3, pixel (4, 0) | direction (2, 1, 1) | x = 4.5 − 2.5 = 2, y = 1.5 − 0 − 0.5 = 1 |
| Camera | 5 × 3, pixel (0, 2) | direction (−2, −1, 1) | x = 0.5 − 2.5 = −2, y = 1.5 − 2 − 0.5 = −1 |
| render | 5 × 3, red sphere at (0, 0, 6), radius 5 | a plus: (2, 0), (1, 1), (2, 1), (3, 1), (2, 2) red, the 10 others black | L = (0, 0, −7), b = −14, c = 24, Δ = 196 − 96a. A hit when a = x² + y² + 1 ≤ 2 |
| PngSaver | 2 × 2, black except (1, 0) = (1, 0.5, 0) | 2 × 2, bytes 0 0 0, 255 128 0, 0 0 0, 0 0 0 | 0.5 × 255 = 127.5, rounded to 128 |

The plus, pixel by pixel:

| Pixel | D | a | Δ | t |
| --- | --- | --- | --- | --- |
| (2, 1) | (0, 0, 1) | 1 | 100 | 2 or 12 |
| (3, 1), (1, 1), (2, 0), (2, 2) | (±1, 0, 1) or (0, ±1, 1) | 2 | 4 | 3 or 4: the 3-4-5 triangle, (3, 0, 2) − C = (3, 0, −4) |
| (3, 0) and the other diagonals | (±1, ±1, 1) | 3 | −92 | none |
| (4, 1), (0, 1) | (±2, 0, 1) | 5 | −284 | none |
| Corners | (±2, ±1, 1) | 6 | −380 | none |

The picture in `main`, with the spike's sphere: a ray hits when x² + y² ≤ 1/3, so the disc has a radius of 0.577 on a screen 2 wide and 1.5 high, about 115 pixels in a 400 × 300 image. The PNG file is 735 bytes. The same picture would take 804 KB as a text PPM.

## The classes

**src/image/image.h**
```cpp
#pragma once

#include <vector>

#include "colour/colour.h"

class Image {
  public:
    Image(int width, int height);

    int width() const;
    int height() const;

    Colour pixel(int column, int row) const;
    void setPixel(int column, int row, const Colour& colour);

  private:
    int index(int column, int row) const;

    int _width;
    int _height;
    std::vector<Colour> _pixels;
};
```

**src/image/image.cpp**
```cpp
#include "image/image.h"

Image::Image(int width, int height)
    : _width(width), _height(height), _pixels(width * height, Colour(0, 0, 0)) {}

int Image::width() const { return _width; }
int Image::height() const { return _height; }

Colour Image::pixel(int column, int row) const {
    return _pixels[index(column, row)];
}

void Image::setPixel(int column, int row, const Colour& colour) {
    _pixels[index(column, row)] = colour;
}

int Image::index(int column, int row) const {
    return row * _width + column;
}
```

**src/render/camera.h**
```cpp
#pragma once

#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "math/vector.h"

class Camera {
  public:
    Camera(const Vector& eye, const Vector& screenCentre, double screenWidth);

    Ray rayThroughPixel(int column, int row, int width, int height) const;
    Image render(const Sphere& sphere, int width, int height) const;

  private:
    Vector _eye;
    Vector _screenCentre;
    double _screenWidth;
};
```

**src/render/camera.cpp**
```cpp
#include "render/camera.h"

#include "render/trace.h"

Camera::Camera(const Vector& eye, const Vector& screenCentre, double screenWidth)
    : _eye(eye), _screenCentre(screenCentre), _screenWidth(screenWidth) {}

Ray Camera::rayThroughPixel(int column, int row, int width, int height) const {
    double pixelSize = _screenWidth / width;
    double x = (column + 0.5 - width / 2.0) * pixelSize;
    double y = (height / 2.0 - row - 0.5) * pixelSize;

    Vector pixel = _screenCentre + Vector(x, y, 0);
    return Ray(_eye, pixel - _eye);
}

Image Camera::render(const Sphere& sphere, int width, int height) const {
    Image image(width, height);
    for (int row = 0; row < height; row++) {
        for (int column = 0; column < width; column++) {
            Ray ray = rayThroughPixel(column, row, width, height);
            image.setPixel(column, row, trace(ray, sphere));
        }
    }
    return image;
}
```

**src/output/image_saver.h**
```cpp
#pragma once

#include <string>

#include "image/image.h"

class ImageSaver {
  public:
    virtual ~ImageSaver() = default;

    // Every saver writes the whole image to path, or throws a std::runtime_error.
    virtual void save(const Image& image, const std::string& path) const = 0;
};
```

**src/output/png_saver.h**
```cpp
#pragma once

#include <string>

#include "image/image.h"
#include "output/image_saver.h"

class PngSaver : public ImageSaver {
  public:
    void save(const Image& image, const std::string& path) const override;
};
```

**src/output/png_saver.cpp**
```cpp
#include "output/png_saver.h"

#include <cmath>
#include <stdexcept>
#include <vector>

#include "lodepng.h"

static unsigned char toByte(double value) {
    return static_cast<unsigned char>(std::lround(value * 255));
}

void PngSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes;
    for (int row = 0; row < image.height(); row++) {
        for (int column = 0; column < image.width(); column++) {
            Colour colour = image.pixel(column, row);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }

    unsigned error = lodepng::encode(path, bytes, image.width(), image.height(), LCT_RGB);
    if (error != 0) {
        throw std::runtime_error(lodepng_error_text(error));
    }
}
```

**src/main.cpp**
```cpp
#include <iostream>
#include <string>

#include "colour/colour.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "math/vector.h"
#include "output/png_saver.h"
#include "render/camera.h"

int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    Image image = camera.render(sphere, 400, 300);

    std::string path = "image.png";
    PngSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
```

## The tests

**tests/image/test_image.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "image/image.h"
#include "test_helpers.h"

TEST_CASE("an image has the width and height it was made with", "[image]") {
    Image image(5, 3);

    REQUIRE(image.width() == 5);
    REQUIRE(image.height() == 3);
}

TEST_CASE("a new image is black everywhere", "[image]") {
    Image image(5, 3);

    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 5; column++) {
            requireColoursEqual(image.pixel(column, row), Colour(0, 0, 0));
        }
    }
}

TEST_CASE("setting a pixel changes that pixel only", "[image]") {
    Image image(5, 3);

    image.setPixel(4, 0, Colour(1, 0, 0));

    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 5; column++) {
            if (column == 4 && row == 0) {
                requireColoursEqual(image.pixel(column, row), Colour(1, 0, 0));
            } else {
                requireColoursEqual(image.pixel(column, row), Colour(0, 0, 0));
            }
        }
    }
}
```

The two tests from the spike now go through `rayThroughPixel`, as the one pixel of a 1 × 1 image.

**tests/render/test_camera.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "math/vector.h"
#include "render/camera.h"
#include "test_helpers.h"

// This morning's tests: the one pixel of a 1 by 1 image is the centre of the screen.
TEST_CASE("in a 1 by 1 image, the ray goes from the eye to the screen centre", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);

    Ray ray = camera.rayThroughPixel(0, 0, 1, 1);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("in a 1 by 1 image, the ray has direction screen centre - eye", "[camera]") {
    Camera camera(Vector(1, 2, -1), Vector(4, 6, -1), 2);

    Ray ray = camera.rayThroughPixel(0, 0, 1, 1);

    requireVectorsEqual(ray.origin(), Vector(1, 2, -1));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}

// The board's 5 by 3 grid, on a screen 5 wide: one pixel is 1 across.
TEST_CASE("the centre pixel's ray goes straight ahead", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);

    Ray ray = camera.rayThroughPixel(2, 1, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("the top-right pixel's ray goes right and up", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);

    Ray ray = camera.rayThroughPixel(4, 0, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(2, 1, 1));
}

TEST_CASE("the bottom-left pixel's ray goes left and down", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);

    Ray ray = camera.rayThroughPixel(0, 2, 5, 3);

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(-2, -1, 1));
}

TEST_CASE("render gives an image of the size asked for", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Sphere sphere(Vector(0, 0, 6), 5, Colour(1, 0, 0));

    Image image = camera.render(sphere, 5, 3);

    REQUIRE(image.width() == 5);
    REQUIRE(image.height() == 3);
}

TEST_CASE("render colours the pixels whose ray hits the sphere: a plus", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Sphere sphere(Vector(0, 0, 6), 5, Colour(1, 0, 0));

    Image image = camera.render(sphere, 5, 3);

    std::vector<std::string> expected = {
        "..#..",
        ".###.",
        "..#..",
    };
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 5; column++) {
            if (expected[row][column] == '#') {
                requireColoursEqual(image.pixel(column, row), Colour(1, 0, 0));
            } else {
                requireColoursEqual(image.pixel(column, row), Colour(0, 0, 0));
            }
        }
    }
}
```

**tests/output/test_png_saver.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include <vector>

#include "colour/colour.h"
#include "image/image.h"
#include "lodepng.h"
#include "output/png_saver.h"

TEST_CASE("a PNG file holds the pixels row by row, from the top", "[png]") {
    Image image(2, 2);
    image.setPixel(1, 0, Colour(1, 0.5, 0));

    PngSaver saver;
    saver.save(image, "test_png_saver.png");

    std::vector<unsigned char> bytes;
    unsigned width = 0;
    unsigned height = 0;
    unsigned error = lodepng::decode(bytes, width, height, "test_png_saver.png", LCT_RGB);
    REQUIRE(error == 0);
    REQUIRE(width == 2);
    REQUIRE(height == 2);

    std::vector<int> actual(bytes.begin(), bytes.end());
    std::vector<int> expected = {0, 0, 0, 255, 128, 0, 0, 0, 0, 0, 0, 0};
    REQUIRE(actual == expected);
}
```

## The build files

In `CMakeLists.txt`, LodePNG comes before `raytracer_core`, which gets two new sources and links LodePNG as `PRIVATE`:

**CMakeLists.txt**
```cmake
# LodePNG writes our PNG files. It has no CMake project of its own, so we build it here.
include(FetchContent)
FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG        7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_MakeAvailable(lodepng)
add_library(lodepng STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng PUBLIC ${lodepng_SOURCE_DIR})

# All real code lives in a library so that tests and the app share it.
add_library(raytracer_core
  src/math/vector.cpp
  src/colour/colour.cpp
  src/geometry/ray.cpp
  src/geometry/sphere.cpp
  src/render/camera.cpp
  src/render/trace.cpp
  src/image/image.cpp
  src/output/png_saver.cpp)
target_include_directories(raytracer_core PUBLIC src)
target_link_libraries(raytracer_core PRIVATE raytracer_warnings lodepng)
```

The test target links `lodepng` too, because its test reads the file back:

**tests/CMakeLists.txt**
```cmake
add_executable(raytracer_tests
  test_helpers.cpp
  colour/test_colour.cpp
  geometry/test_ray.cpp
  geometry/test_sphere.cpp
  math/test_vector.cpp
  render/test_camera.cpp
  render/test_trace.cpp
  image/test_image.cpp
  output/test_png_saver.cpp
)
target_include_directories(raytracer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_tests PRIVATE raytracer_core raytracer_warnings lodepng Catch2::Catch2WithMain)
```

`.gitignore` gets one line, `image.png`.

## Our ADR

Yours may have another number, especially if you wrote an ADR for Colour after the spike, and it should carry your own comparison.

**docs/adr/0007-png-output.md**
```markdown
# 7. Save images as PNG with LodePNG

## Context

The client opens our images in ordinary viewers, so we save them as PNG. PNG is compressed and has checksums, so we use a library rather than write it ourselves.

We compared four options:

- **libpng.** The reference library. Its API is in C and takes many calls to save one image, and it is not in our dev container.
- **stb_image_write.** A single header, in the public domain. Its API is in C with raw pointers, and its PNG files are larger.
- **LodePNG.** One `.cpp` and one `.h`, under the zlib licence, with no dependencies. Its API is in C++ and uses `std::vector`. It is slower than the others at saving.
- **Writing PPM ourselves.** No library is needed, but most viewers can't open PPM, and the files are far bigger.

## Decision

We will save images with LodePNG. CMake downloads it with `FetchContent`, like Catch2, pinned to commit `7b2893e35891c0c85bee5595caafaf3c2044b409`, because LodePNG has no releases.

Only `src/output/` uses LodePNG, behind our own interface `ImageSaver`. Changing library or format then means writing one new class.

## Status

Accepted

## Consequences

- The client can open our images in ordinary viewers.
- LodePNG is two files with no dependencies, and it is not added to the dev container: CMake downloads it.
- The first configure needs internet access to download LodePNG from its repository, in the dev container and in CI, as it already does for Catch2.
- LodePNG has no releases, so we pin a commit. Upgrading it is a manual change to the pinned commit.
- LodePNG is slower than the other libraries at saving. We accept this for its simple C++ API.
- The rest of the code does not include LodePNG. Changing library or format means a new class behind `ImageSaver`, and no change to the code that calls it.
- `ImageSaver` is one more layer, and for now it has a single implementation.
```

## Check that your tests catch mistakes

Green only proves what the tests check. Make each change below by hand, one at a time, run `make test`, then undo it. With the files on this page, these are the tests that fail:

| Change | Tests that fail |
| --- | --- |
| y not turned round: `row + 0.5 - height / 2.0` | The top right and bottom left pixels, nothing else. The plus is the same upside down |
| `width / 2` instead of `width / 2.0`, in the x line only | Every test of `rayThroughPixel`, and the plus |
| `column - width / 2.0`, without the 0.5 | The same six |
| `row * _height + column` in `index` | "Setting a pixel changes only that pixel", and the plus: (4, 0) and (1, 1) land on the same index |
| `render` never calls `setPixel` | The plus only. The black pixels pass anyway |
| The two `for` lines swapped in `PngSaver::save` | The PNG test: the orange pixel comes third |
| `toByte` without `std::lround` | The PNG test: 127 instead of 128 |
| r and b swapped in `PngSaver::save` | The PNG test: 0 128 255 instead of 255 128 0 |

If one of your changes stays green, look for the test that should have caught it, and ask why it didn't.
