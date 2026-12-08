#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>
#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "io/scene_loader.h"
#include "material/material.h"
#include "test_helpers.h"

namespace {
const char* validScene = R"json(
{
  "image": {"width": 3, "height": 5},
  "camera": {
    "eye": {"x": 1, "y": 2, "z": -3},
    "screenCentre": {"x": 1, "y": 2, "z": 1},
    "screenWidth": 6
  },
  "reflections": 2,
  "ambient": 0.1,
  "background": {"r": 0.1, "g": 0.2, "b": 0.3},
  "sun": {
    "direction": {"x": 1, "y": -1.5, "z": 0.8}
  },
  "objects": [
    {
      "type": "sphere",
      "position": {"x": 0, "y": 0, "z": 1},
      "radius": 1,
      "material": {"colour": {"r": 0.9, "g": 0.2, "b": 0.1}, "reflectivity": 0.5}
    },
    {
      "type": "plane",
      "position": {"x": 0, "y": -1, "z": 0},
      "normal": {"x": 0, "y": 1, "z": 0},
      "material": {"colour": {"r": 0.7, "g": 0.7, "b": 0.7}, "reflectivity": 0.2}
    }
  ]
}
)json";

void writeScene(const std::filesystem::path& path, const char* contents) {
    std::ofstream file(path);
    file << contents;
}
}

TEST_CASE("SceneLoader loads image, camera, sphere, and plane", "[scene-loader]") {
    const std::filesystem::path path = "scene_loader_valid_test.json";
    writeScene(path, validScene);

    const LoadedScene loaded = SceneLoader::load(path);
    CHECK(loaded.width == 3);
    CHECK(loaded.height == 5);
    requireVectorsEqual(loaded.camera.position(), Vector(1.0, 2.0, -3.0));

    const Ray centreRay = loaded.camera.rayForPixel(1, 2);
    requireVectorsEqual(centreRay.direction(), Vector(0.0, 0.0, 1.0));
    const Ray topLeftRay = loaded.camera.rayForPixel(0, 0);
    requireVectorsEqual(topLeftRay.direction(), Vector(-0.5, 1.0, 1.0));

    const auto sphereHit = loaded.scene.nearestHit(Ray(
        Vector(0.0, 0.0, -3.0), Vector(0.0, 0.0, 1.0)));
    REQUIRE(sphereHit.has_value());
    REQUIRE(sphereHit->material != nullptr);
    CHECK_THAT(sphereHit->material->reflectivity(), Catch::Matchers::WithinAbs(0.5, 1e-6));

    const auto planeHit = loaded.scene.nearestHit(Ray(
        Vector(4.0, 0.0, 0.0), Vector(0.0, -1.0, 0.0)));
    REQUIRE(planeHit.has_value());
    REQUIRE(planeHit->material != nullptr);
    CHECK_THAT(planeHit->material->reflectivity(), Catch::Matchers::WithinAbs(0.2, 1e-6));

    std::filesystem::remove(path);
}

TEST_CASE("SceneLoader inverts sunlight direction and applies reflections", "[scene-loader]") {
    const std::filesystem::path path = "scene_loader_lighting_test.json";
    writeScene(path, validScene);

    const LoadedScene loaded = SceneLoader::load(path);
    const Colour actual = loaded.scene.trace(
        Ray(Vector(4.0, 0.0, 0.0), Vector(0.0, -1.0, 0.0)));

    const double sunY = 1.5 / std::sqrt(1.0 + 1.5 * 1.5 + 0.8 * 0.8);
    const double intensity = 0.1 + 0.9 * sunY;
    const Colour local(0.7 * intensity, 0.7 * intensity, 0.7 * intensity);
    const Colour expected = local * 0.8 + Colour(0.1, 0.2, 0.3) * 0.2;
    requireColoursEqual(actual, expected);

    std::filesystem::remove(path);
}

TEST_CASE("SceneLoader rejects malformed and incomplete JSON", "[scene-loader]") {
    const std::filesystem::path path = "scene_loader_invalid_test.json";
    writeScene(path, "{ malformed");
    REQUIRE_THROWS_AS(SceneLoader::load(path), std::runtime_error);

    writeScene(path, "{}");
    REQUIRE_THROWS_AS(SceneLoader::load(path), std::runtime_error);

    std::filesystem::remove(path);
}
