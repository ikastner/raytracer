#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "geometry/triangle.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Ray hits triangle with expected t, point, and unit normal", "[triangle]") {
    const Triangle tri(Vector(0.0, 0.0, 5.0), Vector(4.0, 0.0, 5.0), Vector(1.0, 3.0, 5.0));
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, 1.0));

    const auto hit = tri.isHitBy(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(4.0, 1e-6));
    requireVectorsEqual(hit->point, Vector(1.5, 1.0, 5.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 0.0, -1.0));
}

TEST_CASE("Ray misses triangle when hitting plane outside edges", "[triangle]") {
    const Triangle tri(Vector(0.0, 0.0, 5.0), Vector(4.0, 0.0, 5.0), Vector(1.0, 3.0, 5.0));
    const Ray ray(Vector(3.5, 2.5, 1.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(tri.isHitBy(ray).has_value());
}

TEST_CASE("Parallel ray misses triangle", "[triangle]") {
    const Triangle tri(Vector(0.0, 0.0, 5.0), Vector(4.0, 0.0, 5.0), Vector(1.0, 3.0, 5.0));
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(1.0, 0.0, 0.0));

    REQUIRE_FALSE(tri.isHitBy(ray).has_value());
}

TEST_CASE("Triangle behind ray origin is missed", "[triangle]") {
    const Triangle tri(Vector(0.0, 0.0, 5.0), Vector(4.0, 0.0, 5.0), Vector(1.0, 3.0, 5.0));
    const Ray ray(Vector(1.5, 1.0, 1.0), Vector(0.0, 0.0, -1.0));

    REQUIRE_FALSE(tri.isHitBy(ray).has_value());
}
