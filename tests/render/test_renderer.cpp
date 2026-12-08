#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <vector>

#include "colour/colour.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "render/image.h"
#include "render/renderer.h"
#include "render/scene.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Renderer::renderTile reassembled with Image::blit matches single-pass Renderer::render", "[renderer]") {
    const Light sun(Vector(-1.0, 1.5, -1.0), Colour(1.0, 1.0, 0.95));
    Scene scene(sun, Colour(0.45, 0.65, 0.95), 0.15);

    auto sphereMat = std::make_shared<LambertShader>(Colour(0.9, 0.25, 0.2));
    auto floorMat = std::make_shared<LambertShader>(Colour(0.75, 0.75, 0.75));
    scene.addShape(std::make_unique<Sphere>(Vector(0.0, 0.0, 1.5), 1.0, sphereMat));
    scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floorMat));

    constexpr unsigned int width = 17;
    constexpr unsigned int height = 11;
    const Camera camera(Vector(0.0, 0.5, -3.5), width, height);

    const Renderer renderer;
    const Image full = renderer.render(scene, camera, width, height);

    // 4 asymmetric tiles covering the 17x11 image
    const std::vector<Tile> tiles = {
        {0, 0, 10, 6},
        {10, 0, 7, 6},
        {0, 6, 10, 5},
        {10, 6, 7, 5},
    };

    Image reassembled(width, height);
    for (const auto& tile : tiles) {
        const Image tileImg = renderer.renderTile(scene, camera, tile);
        reassembled.blit(tileImg, tile.x, tile.y);
    }

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const Colour& expected = full.pixelAt(x, y);
            const Colour& actual = reassembled.pixelAt(x, y);
            REQUIRE_THAT(actual.get_r(), WithinAbs(expected.get_r(), 1e-12));
            REQUIRE_THAT(actual.get_g(), WithinAbs(expected.get_g(), 1e-12));
            REQUIRE_THAT(actual.get_b(), WithinAbs(expected.get_b(), 1e-12));
        }
    }
}
