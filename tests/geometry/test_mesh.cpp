#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "geometry/mesh.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Ray hits a mesh containing one triangle", "[mesh]") {
    const Mesh mesh({Triangle(Vector(0.0, 0.0, 5.0),
                              Vector(4.0, 0.0, 5.0),
                              Vector(1.0, 3.0, 5.0))});
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, 1.0));

    const auto hit = mesh.isHitBy(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(4.0, 1e-6));
    requireVectorsEqual(hit->point, Vector(1.5, 1.0, 5.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 0.0, -1.0));
}

TEST_CASE("Ray misses an empty mesh", "[mesh]") {
    const Mesh mesh({});
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(mesh.isHitBy(ray).has_value());
}

TEST_CASE("Ray misses a mesh when it misses every triangle", "[mesh]") {
    const Mesh mesh({
        Triangle(Vector(0.0, 0.0, 5.0), Vector(4.0, 0.0, 5.0), Vector(1.0, 3.0, 5.0)),
        Triangle(Vector(0.0, 0.0, 9.0), Vector(4.0, 0.0, 9.0), Vector(1.0, 3.0, 9.0))
    });
    const Ray ray(Vector(3.5, 2.5, 1.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(mesh.isHitBy(ray).has_value());
}

TEST_CASE("Mesh returns the closest hit regardless of triangle order", "[mesh]") {
    const Triangle nearTriangle(Vector(0.0, 0.0, 5.0), Vector(4.0, 0.0, 5.0), Vector(1.0, 3.0, 5.0));
    const Triangle farTriangle(Vector(0.0, 0.0, 9.0), Vector(4.0, 0.0, 9.0), Vector(1.0, 3.0, 9.0));
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, 1.0));

    SECTION("Near triangle first") {
        const Mesh mesh({nearTriangle, farTriangle});
        const auto hit = mesh.isHitBy(ray);
        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(4.0, 1e-6));
        requireVectorsEqual(hit->point, Vector(1.5, 1.0, 5.0));
    }

    SECTION("Far triangle first") {
        const Mesh mesh({farTriangle, nearTriangle});
        const auto hit = mesh.isHitBy(ray);
        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(4.0, 1e-6));
        requireVectorsEqual(hit->point, Vector(1.5, 1.0, 5.0));
    }
}
