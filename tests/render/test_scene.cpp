#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>

#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "material/flat_shader.h"
#include "material/lambert_shader.h"
#include "render/scene.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Scene::nearestHit returns closest shape regardless of insertion order", "[scene]")
{
    const Light sun(Vector(0.0, 1.0, 0.0), Colour(1.0, 1.0, 1.0));
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, -1.0));

    Scene nearFirst(sun);
    nearFirst.addShape(std::make_unique<Sphere>(Vector(0.0, 0.0, -3.0), 1.0));
    nearFirst.addShape(std::make_unique<Sphere>(Vector(0.0, 0.0, -7.0), 1.0));
    const auto hitA = nearFirst.nearestHit(ray);
    REQUIRE(hitA.has_value());
    REQUIRE_THAT(hitA->t, WithinAbs(2.0, 1e-6));

    Scene farFirst(sun);
    farFirst.addShape(std::make_unique<Sphere>(Vector(0.0, 0.0, -7.0), 1.0));
    farFirst.addShape(std::make_unique<Sphere>(Vector(0.0, 0.0, -3.0), 1.0));
    const auto hitB = farFirst.nearestHit(ray);
    REQUIRE(hitB.has_value());
    REQUIRE_THAT(hitB->t, WithinAbs(2.0, 1e-6));
}

TEST_CASE("Scene::trace shades lit floor and casts shadow under sphere", "[scene]")
{
    const Light sun(Vector(0.0, 1.0, 0.0), Colour(1.0, 1.0, 1.0));
    Scene scene(sun, Colour(0.1, 0.2, 0.3));

    auto floorMat = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8));
    auto sphereMat = std::make_shared<LambertShader>(Colour(0.9, 0.2, 0.2));

    scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floorMat));
    scene.addShape(std::make_unique<Sphere>(Vector(0.0, 2.0, -4.0), 1.0, sphereMat));

    // Lit floor away from sphere
    const Ray litRay(Vector(5.0, 0.0, -4.0), Vector(0.0, -1.0, 0.0));
    requireColoursEqual(scene.trace(litRay), Colour(0.8, 0.8, 0.8));

    // Floor directly underneath sphere -> in shadow
    const Ray shadowRay(Vector(0.0, 0.0, -4.0), Vector(0.0, -1.0, 0.0));
    requireColoursEqual(scene.trace(shadowRay), Colour(0.0, 0.0, 0.0));

    // Ray pointing into sky -> background colour
    const Ray skyRay(Vector(5.0, 0.0, -4.0), Vector(0.0, 1.0, 0.0));
    requireColoursEqual(scene.trace(skyRay), Colour(0.1, 0.2, 0.3));
}

TEST_CASE("Scene::trace applies ambient light inside cast shadows", "[scene]")
{
    const Light sun(Vector(0.0, 1.0, 0.0), Colour(1.0, 1.0, 1.0));
    Scene scene(sun, Colour(0.0, 0.0, 0.0), 0.15);

    auto floorMat = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8));
    auto sphereMat = std::make_shared<LambertShader>(Colour(0.9, 0.2, 0.2));

    scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floorMat));
    scene.addShape(std::make_unique<Sphere>(Vector(0.0, 2.0, -4.0), 1.0, sphereMat));

    // Floor in shadow receives ambient light: 0.8 * 0.15 = 0.12
    const Ray shadowRay(Vector(0.0, 0.0, -4.0), Vector(0.0, -1.0, 0.0));
    requireColoursEqual(scene.trace(shadowRay), Colour(0.12, 0.12, 0.12));
}

namespace
{

    // Mirror floor at y = -1 with a flat-coloured triangle (in the plane x = 2) that the bounced ray hits.
    Scene mirrorFloorScene(double reflectivity, unsigned int maxReflections)
    {
        Scene scene(Light(Vector(0.0, 1.0, 0.0), Colour(1.0, 1.0, 1.0)));
        scene.setMaxReflections(maxReflections);

        auto floor = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8), reflectivity);
        auto wall = std::make_shared<FlatShader>(Colour(0.2, 0.4, 0.6));

        scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floor));
        scene.addShape(std::make_unique<Triangle>(Vector(2.0, 0.0, -1.0),
                                                  Vector(2.0, 0.0, 1.0),
                                                  Vector(2.0, 2.0, 0.0),
                                                  wall));
        return scene;
    }

    // Comes down at 45 degrees, hits the floor at (0, -1, 0), bounces up towards the sphere.
    Ray diagonalRay()
    {
        return Ray(Vector(-1.0, 0.0, 0.0), Vector(1.0, -1.0, 0.0).normalised());
    }

} // namespace

TEST_CASE("Scene::trace ignores mirrors when maxReflections is 0", "[scene][reflection]")
{
    const Scene scene = mirrorFloorScene(1.0, 0);

    requireColoursEqual(scene.trace(diagonalRay()), Colour(0.8, 0.8, 0.8));
}

TEST_CASE("Scene::trace adds reflected colour on a full mirror", "[scene][reflection]")
{
    const Scene scene = mirrorFloorScene(1.0, 1);

    // local (0.8, 0.8, 0.8) + 1.0 * reflected (0.2, 0.4, 0.6)
    requireColoursEqual(scene.trace(diagonalRay()), Colour(1.0, 1.2, 1.4));
}

TEST_CASE("Scene::trace adds local and reflected colour scaled by reflectivity", "[scene][reflection]")
{
    const Scene scene = mirrorFloorScene(0.5, 1);

    // (0.8, 0.8, 0.8) + 0.5 * (0.2, 0.4, 0.6)
    requireColoursEqual(scene.trace(diagonalRay()), Colour(0.9, 1.0, 1.1));
}

namespace
{

    // Minimal test material: constant colour, configurable reflectivity.
    class FixedMirror : public Material
    {
    private:
        Colour colour_;
        double reflectivity_ = 0.0;

    public:
        FixedMirror(const Colour &colour, double reflectivity)
            : colour_(colour), reflectivity_(reflectivity) {}

        [[nodiscard]] Colour shade(const HitInfo &, const Light &) const override { return colour_; }
        [[nodiscard]] double reflectivity() const override { return reflectivity_; }
    };

    // Red mirror floor at y = -1 facing a blue mirror ceiling at y = 3.
    // The light travels along x, parallel to both planes, so nothing is ever in shadow.
    Scene facingMirrorsScene(double reflectivity, unsigned int maxReflections)
    {
        Scene scene(Light(Vector(1.0, 0.0, 0.0), Colour(1.0, 1.0, 1.0)));
        scene.setMaxReflections(maxReflections);

        auto floor = std::make_shared<FixedMirror>(Colour(1.0, 0.0, 0.0), reflectivity);
        auto ceiling = std::make_shared<FixedMirror>(Colour(0.0, 0.0, 1.0), reflectivity);

        scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floor));
        scene.addShape(std::make_unique<Plane>(Vector(0.0, 3.0, 0.0), Vector(0.0, -1.0, 0.0), ceiling));
        return scene;
    }

} // namespace

TEST_CASE("Scene::trace adds background when the reflected ray escapes", "[scene][reflection]")
{
    Scene scene(Light(Vector(0.0, 1.0, 0.0), Colour(1.0, 1.0, 1.0)), Colour(0.1, 0.2, 0.3));
    scene.setMaxReflections(1);
    auto floor = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8), 1.0);
    scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floor));

    // local (0.8, 0.8, 0.8) + 1.0 * background (0.1, 0.2, 0.3)
    requireColoursEqual(scene.trace(diagonalRay()), Colour(0.9, 1.0, 1.1));
}

TEST_CASE("Scene::trace does not bounce when reflectivity is 0", "[scene][reflection]")
{
    requireColoursEqual(facingMirrorsScene(0.0, 5).trace(diagonalRay()), Colour(1.0, 0.0, 0.0));
}

TEST_CASE("Scene::trace stops bouncing at maxReflections", "[scene][reflection]")
{
    // floor, ceiling, floor: F + 0.5 * (C + 0.5 * F) = 1.25 * F + 0.5 * C
    requireColoursEqual(facingMirrorsScene(0.5, 2).trace(diagonalRay()), Colour(1.25, 0.0, 0.5));
}

TEST_CASE("Scene::trace terminates between two facing perfect mirrors", "[scene][reflection]")
{
    // Hits alternate floor, ceiling, floor, ceiling: F + C + F + C = (2, 0, 2)
    requireColoursEqual(facingMirrorsScene(1.0, 3).trace(diagonalRay()), Colour(2.0, 0.0, 2.0));
}

namespace
{

    // Mirror floor reflecting a lit wall; an optional sphere above the wall hit point blocks the sun.
    Scene shadowInMirrorScene(bool withBlocker)
    {
        Scene scene(Light(Vector(0.0, 1.0, 0.0), Colour(1.0, 1.0, 1.0)), Colour(0.0, 0.0, 0.0), 0.15);
        scene.setMaxReflections(1);

        auto floor = std::make_shared<LambertShader>(Colour(0.8, 0.8, 0.8), 1.0);
        auto wall = std::make_shared<FlatShader>(Colour(0.2, 0.4, 0.6));

        scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floor));
        scene.addShape(std::make_unique<Triangle>(Vector(2.0, 0.0, -1.0),
                                                  Vector(2.0, 0.0, 1.0),
                                                  Vector(2.0, 2.0, 0.0),
                                                  wall));
        if (withBlocker)
        {
            scene.addShape(std::make_unique<Sphere>(Vector(2.0, 3.0, 0.0), 0.5));
        }
        return scene;
    }

} // namespace

TEST_CASE("Scene::trace shows a cast shadow seen in a mirror", "[scene][reflection]")
{
    // local floor (0.8, 0.8, 0.8) + 1.0 * lit wall (0.2, 0.4, 0.6)
    requireColoursEqual(shadowInMirrorScene(false).trace(diagonalRay()), Colour(1.0, 1.2, 1.4));

    // With a sphere above that point the reflected wall is in shadow: ambient only, 0.15 * colour.
    requireColoursEqual(shadowInMirrorScene(true).trace(diagonalRay()), Colour(0.83, 0.86, 0.89));
}