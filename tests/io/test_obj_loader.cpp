#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "geometry/mesh.h"
#include "io/obj_loader.h"
#include "material/lambert_shader.h"
#include "render/scene.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("ObjLoader splits a quad into triangles 1-2-3 and 1-3-4", "[obj]") {
    std::string face;
    SECTION("Position indices") {
        face = "f 1 2 3 4\n";
    }
    SECTION("Position texture and normal references") {
        face = "f 1/4/1 2/3/1 3/2/1 4/1/1\n";
    }
    std::istringstream input(
        "v 0 0 5\nv 4 0 5\nv 3 2 5\nv -1 3 5\n"
        "vt 0.2 0.7\nvt 0.8 0.3\nvt 0.4 0.9\nvt 0.1 0.6\n"
        "vn 0 0 1\n" + face);
    const ObjLoader loader;

    const auto triangles = loader.load(input);

    REQUIRE(triangles.size() == 2);
    requireVectorsEqual(triangles[0][0], Vector(0.0, 0.0, 5.0));
    requireVectorsEqual(triangles[0][1], Vector(4.0, 0.0, 5.0));
    requireVectorsEqual(triangles[0][2], Vector(3.0, 2.0, 5.0));
    requireVectorsEqual(triangles[1][0], Vector(0.0, 0.0, 5.0));
    requireVectorsEqual(triangles[1][1], Vector(3.0, 2.0, 5.0));
    requireVectorsEqual(triangles[1][2], Vector(-1.0, 3.0, 5.0));
}

TEST_CASE("ObjLoader rejects faces without three or four vertices", "[obj]") {
    std::string face;
    SECTION("No vertices") { face = "f\n"; }
    SECTION("One vertex") { face = "f 1\n"; }
    SECTION("Two vertices") { face = "f 1 2\n"; }
    SECTION("Five vertices") { face = "f 1 2 3 4 5\n"; }
    SECTION("Six vertices") { face = "f 1 2 3 4 5 6\n"; }
    std::istringstream input(
        "v 0 0 5\nv 4 0 5\nv 3 2 5\nv -1 3 5\nv -2 1 5\nv -1 -1 5\n" + face);
    const ObjLoader loader;

    REQUIRE_THROWS_AS(static_cast<void>(loader.load(input)), std::invalid_argument);
}

TEST_CASE("Loaded OBJ mesh preserves its material and shades the scene", "[obj][mesh][material]") {
    std::istringstream input("v 0 0 5\nv 4 0 5\nv 1 3 5\nf 1 2 3\n");
    const ObjLoader loader;
    const auto material = std::make_shared<LambertShader>(Colour(0.2, 0.75, 0.45));
    std::vector<Triangle> triangles;
    for (const auto& vertices : loader.load(input)) {
        triangles.emplace_back(vertices[0], vertices[1], vertices[2], material);
    }
    const Light light(Vector(0.0, 0.0, -1.0), Colour(0.5, 1.0, 0.25));
    Scene scene(light, Colour(0.45, 0.65, 0.95), 0.0);
    scene.addShape(std::make_unique<Mesh>(triangles));
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, 1.0));

    const auto hit = scene.nearestHit(ray);

    REQUIRE(hit.has_value());
    REQUIRE(hit->material == material.get());
    REQUIRE_THAT(hit->t, WithinAbs(4.0, 1e-6));
    requireColoursEqual(scene.trace(ray), Colour(0.1, 0.75, 0.1125));
}

TEST_CASE("ObjLoader reads vertices and a triangular face", "[obj]") {
    std::istringstream input("v 0 0 5\nv 4 0 5\nv 1 3 5\nf 1 2 3\n");
    const ObjLoader loader;

    const auto triangles = loader.load(input);

    REQUIRE(triangles.size() == 1);
    const Mesh mesh({Triangle(triangles[0][0], triangles[0][1], triangles[0][2])});
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, 1.0));
    const auto hit = mesh.isHitBy(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(4.0, 1e-6));
    requireVectorsEqual(hit->point, Vector(1.5, 1.0, 5.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 0.0, -1.0));
}

TEST_CASE("ObjLoader reads multiple faces with shared vertices and reordered indices", "[obj]") {
    std::istringstream input(
        "v 0 0 5\n"
        "v 4 0 5\n"
        "v 1 3 5\n"
        "v 6 4 9\n"
        "f 3 1 2\n"
        "f 2 4 3\n");
    const ObjLoader loader;

    const auto triangles = loader.load(input);

    REQUIRE(triangles.size() == 2);
    requireVectorsEqual(triangles[0][0], Vector(1.0, 3.0, 5.0));
    requireVectorsEqual(triangles[0][1], Vector(0.0, 0.0, 5.0));
    requireVectorsEqual(triangles[0][2], Vector(4.0, 0.0, 5.0));
    requireVectorsEqual(triangles[1][0], Vector(4.0, 0.0, 5.0));
    requireVectorsEqual(triangles[1][1], Vector(6.0, 4.0, 9.0));
    requireVectorsEqual(triangles[1][2], Vector(1.0, 3.0, 5.0));
}

TEST_CASE("ObjLoader reads vertex positions from v/vt/vn face references", "[obj]") {
    std::istringstream input(
        "v 0 0 5\n"
        "v 4 0 5\n"
        "v 1 3 5\n"
        "vt 0.2 0.7\n"
        "vt 0.8 0.3\n"
        "vt 0.4 0.9\n"
        "vn 0 0 1\n"
        "f 3/2/1 1/3/1 2/1/1\n");
    const ObjLoader loader;

    const auto triangles = loader.load(input);

    REQUIRE(triangles.size() == 1);
    requireVectorsEqual(triangles[0][0], Vector(1.0, 3.0, 5.0));
    requireVectorsEqual(triangles[0][1], Vector(0.0, 0.0, 5.0));
    requireVectorsEqual(triangles[0][2], Vector(4.0, 0.0, 5.0));
}
