#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Vector arithmetic and length", "[math]")
{
    const Vector a(1.0, 2.0, 3.0);
    const Vector b(4.0, -1.0, 2.0);

    const Vector sum = a + b;
    REQUIRE_THAT(sum.x(), WithinAbs(5.0, 1e-6));
    REQUIRE_THAT(sum.y(), WithinAbs(1.0, 1e-6));
    REQUIRE_THAT(sum.z(), WithinAbs(5.0, 1e-6));

    const Vector diff = a - b;
    REQUIRE_THAT(diff.x(), WithinAbs(-3.0, 1e-6));
    REQUIRE_THAT(diff.y(), WithinAbs(3.0, 1e-6));
    REQUIRE_THAT(diff.z(), WithinAbs(1.0, 1e-6));

    const Vector scaled = 2.0 * a;
    REQUIRE_THAT(scaled.x(), WithinAbs(2.0, 1e-6));
    REQUIRE_THAT(scaled.y(), WithinAbs(4.0, 1e-6));
    REQUIRE_THAT(scaled.z(), WithinAbs(6.0, 1e-6));

    REQUIRE_THAT(a.dot(b), WithinAbs(8.0, 1e-6));

    const Vector v(3.0, 4.0, 0.0);
    REQUIRE_THAT(v.length(), WithinAbs(5.0, 1e-6));

    const Vector unit = v.normalised();
    REQUIRE_THAT(unit.x(), WithinAbs(0.6, 1e-6));
    REQUIRE_THAT(unit.y(), WithinAbs(0.8, 1e-6));
    REQUIRE_THAT(unit.z(), WithinAbs(0.0, 1e-6));
    REQUIRE_THAT(unit.length(), WithinAbs(1.0, 1e-6));
}

TEST_CASE("Vector cross product", "[math]")
{
    const Vector a(2.0, 3.0, 4.0);
    const Vector b(5.0, 6.0, 7.0);

    const Vector ab = a.cross(b);
    REQUIRE_THAT(ab.x(), WithinAbs(-3.0, 1e-6));
    REQUIRE_THAT(ab.y(), WithinAbs(6.0, 1e-6));
    REQUIRE_THAT(ab.z(), WithinAbs(-3.0, 1e-6));

    const Vector ba = b.cross(a);
    REQUIRE_THAT(ba.x(), WithinAbs(3.0, 1e-6));
    REQUIRE_THAT(ba.y(), WithinAbs(-6.0, 1e-6));
    REQUIRE_THAT(ba.z(), WithinAbs(3.0, 1e-6));
}

TEST_CASE("Vector::reflect mirrors a direction about a unit normal", "[math]")
{
    // Head-on: D = (0,0,1), N = (0,0,-1) -> straight back
    requireVectorsEqual(Vector(0.0, 0.0, 1.0).reflect(Vector(0.0, 0.0, -1.0)),
                        Vector(0.0, 0.0, -1.0));

    // Oblique: D = (1,-1,0) hits a floor with N = (0,1,0) -> bounces up
    requireVectorsEqual(Vector(1.0, -1.0, 0.0).reflect(Vector(0.0, 1.0, 0.0)),
                        Vector(1.0, 1.0, 0.0));

    // Grazing: D parallel to the surface is unchanged
    requireVectorsEqual(Vector(1.0, 0.0, 0.0).reflect(Vector(0.0, 1.0, 0.0)),
                        Vector(1.0, 0.0, 0.0));
}