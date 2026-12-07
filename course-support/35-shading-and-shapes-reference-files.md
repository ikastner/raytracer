> **Section:** NEW | **Page 35/43:** Reference files | **URL:** https://learn.glassworks.tech/raytracer/shading-and-shapes/reference-files

# Reference files

> **TL;DR**
> These are the files at the end of the [step by step](/raytracer/shading-and-shapes/step-by-step), review fixes included. Use them to compare with your project, or to get unstuck. We built them in the dev container, with no warnings: 43 tests pass, `make run` prints `image.png`, and the picture is a ball, lit from the top left, on a grey floor up to the horizon.

Your AI will choose different names, and split the tests differently. That's fine, as long as you can explain every line, and your tests use the same numbers. Copying these files gets you working code, not an understanding of it.

To use them, put each file at the path in its title, from the root of your project, then run `make test` in the container. The files from [the last session](/raytracer/from-pixel-to-image/reference-files) that aren't on this page haven't changed: Vector, Image, ImageSaver, PngSaver and the test helpers.

## The numbers

Every ray below starts at the eye, (0, 0, −1), with direction (0, 0, 1), unless the row says otherwise. Every value is a whole number, a half or a 3-4-5 fraction, from the maths of [Understanding the domain](/raytracer/understanding-the-domain/) and the last two sessions.

| What | Case | Expected | Worked out |
| --- | --- | --- | --- |
| Colour × | 0.5 × (1, 0.5, 0) | (0.5, 0.25, 0) |  |
| Material | orange (1, 0.5, 0), N = (0, 0, −1), L = (0, 0, −1) | (1, 0.5, 0) | N·L = 1 |
| Material | the same, L = (0.6, 0, −0.8) | (0.8, 0.4, 0) | N·L = 0.8: the 3-4-5 triangle |
| Material | the same, L = (1, 0, 0) | black | N·L = 0: grazing |
| Material | the same, L = (0, 0, 1) | black | N·L = −1, kept at 0 |
| Ray `at` | from (0, 8, 0), D = (3, −4, 0) | t = 0: (0, 8, 0). t = 2: (6, 0, 0) | The floor |
| Sphere `hit` | centre (0, 0, 9), radius 5 | t = 5, P = (0, 0, 4), N = (0, 0, −1) | b = −20, c = 75, Δ = 100, t = 5 or 15 |
| Sphere `hit` | centre (3, 0, 9) | t = 6, P = (0, 0, 5), N = (−0.6, 0, −0.8) | c = 84, Δ = 64, t = 6 or 14. P − C = (−3, 0, −4) |
| Sphere `hit` | centre (0, 0, 1), around the eye | t = 7, P = (0, 0, 6), N = (0, 0, 1) | b = −4, c = −21, Δ = 100, t = −3 or 7 |
| Sphere `hit` | centre (6, 0, 9) | nothing | Δ = −44 |
| Sphere `hit` | centre (0, 0, −11) | nothing | t = −15 or −5: both behind |
| `trace` | sphere (0, 0, 9), L = (0, 0, −1) | (1, 0, 0) | The sun behind the eye |
| `trace` | sphere (0, 0, 9), L = (0.6, 0, −0.8) | (0.8, 0, 0) |  |
| `trace` | sphere (3, 0, 9), L = (0, 0, −1) | (0.8, 0, 0) | N·L = 0.8 |
| `trace` | sphere (6, 0, 9) | black | A miss |
| Plane | Q = (0, 0, 0), n = (0, 1, 0), ray from (0, 8, 0), D = (3, −4, 0) | t = 2, P = (6, 0, 0), N = (0, 1, 0) | (−8) / (−4) |
| Plane | Q = (8, 0, 0), n = (3, 4, 0), ray from (−8, 0, 0), D = (4, 3, 0) | t = 2, P = (0, 6, 0), N = (0.6, 0.8, 0) | 48 / 24, with n of length 5 |
| Plane | the floor, D = (5, 0, 0) | nothing | n·D = 0 |
| Plane | the floor, D = (3, 4, 0) | nothing | t = −2 |
| Scene | sphere (0, 0, 9), then a wall through (0, 0, 2), n = (0, 0, −1) | the wall's hit, t = 3 | The sphere's is at t = 5 |
| Scene | sphere (0, 0, 9), then a wall through (0, 0, 20) | the sphere's hit, t = 5 | The wall's is at t = 21 |
| Scene | only a sphere at (6, 0, 9) | nothing |  |
| Scene | toLight (0, 3, −4) | (0, 0.6, −0.8) | 3-4-5 |
| `render` | 5 × 3, screen 5 wide, sphere (0, 0, 6), L = (0, 0, −1) | centre (1, 0, 0), its four neighbours (0.8, 0, 0), the ten others black | N = (0, 0, −1) at the centre, (±0.6, 0, −0.8) and (0, ±0.6, −0.8) around |

The picture in `main`: the sun is (−1, 1, −1), made length 1 by the scene, so the floor's N·L is 13≈0.577\frac{1}{\sqrt{3}} \approx 0.5773​1​≈0.577 everywhere, and the floor is one grey, 0.8×0.577≈0.460.8 \times 0.577 \approx 0.460.8×0.577≈0.46. The brightest point of the ball faces the sun, up and to the left.

## The classes

**src/colour/colour.h**
```cpp
#pragma once

class Colour {
  public:
    Colour(double r, double g, double b);

    double r() const;
    double g() const;
    double b() const;

  private:
    double _r;
    double _g;
    double _b;
};

Colour operator*(double t, const Colour& colour);
```

**src/colour/colour.cpp**
```cpp
#include "colour/colour.h"

Colour::Colour(double r, double g, double b) : _r(r), _g(g), _b(b) {}

double Colour::r() const { return _r; }
double Colour::g() const { return _g; }
double Colour::b() const { return _b; }

Colour operator*(double t, const Colour& colour) {
    return Colour(t * colour.r(), t * colour.g(), t * colour.b());
}
```

**src/material/material.h**
```cpp
#pragma once

#include "colour/colour.h"
#include "math/vector.h"

class Material {
  public:
    explicit Material(const Colour& colour);

    Colour colour() const;

    // normal and toLight must be unit vectors.
    Colour shade(const Vector& normal, const Vector& toLight) const;

  private:
    Colour _colour;
};
```

**src/material/material.cpp**
```cpp
#include "material/material.h"

#include <algorithm>

Material::Material(const Colour& colour) : _colour(colour) {}

Colour Material::colour() const { return _colour; }

Colour Material::shade(const Vector& normal, const Vector& toLight) const {
    double brightness = std::max(0.0, normal.dot(toLight));
    return brightness * _colour;
}
```

**src/geometry/ray.h**
```cpp
#pragma once

#include "math/vector.h"

class Ray {
  public:
    Ray(const Vector& origin, const Vector& direction);

    Vector origin() const;
    Vector direction() const;
    Vector at(double t) const;

  private:
    Vector _origin;
    Vector _direction;
};
```

**src/geometry/ray.cpp**
```cpp
#include "geometry/ray.h"

Ray::Ray(const Vector& origin, const Vector& direction)
    : _origin(origin), _direction(direction) {}

Vector Ray::origin() const { return _origin; }
Vector Ray::direction() const { return _direction; }

Vector Ray::at(double t) const {
    return _origin + t * _direction;
}
```

**src/geometry/hit.h**
```cpp
#pragma once

#include "material/material.h"
#include "math/vector.h"

// Where a ray meets a surface: how far along the ray, the point, the unit normal there, and the material.
struct Hit {
    double t;
    Vector point;
    Vector normal;
    Material material;
};
```

**src/geometry/shape.h**
```cpp
#pragma once

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"

class Shape {
  public:
    virtual ~Shape() = default;

    // Every shape gives its nearest hit in front of the ray's origin, with t > 0 and a unit normal, or nothing.
    virtual std::optional<Hit> hit(const Ray& ray) const = 0;
};
```

**src/geometry/sphere.h**
```cpp
#pragma once

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Sphere : public Shape {
  public:
    Sphere(const Vector& centre, double radius, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;

  private:
    Vector _centre;
    double _radius;
    Material _material;
};
```

**src/geometry/sphere.cpp**
```cpp
#include "geometry/sphere.h"

#include <cmath>

Sphere::Sphere(const Vector& centre, double radius, const Material& material)
    : _centre(centre), _radius(radius), _material(material) {}

std::optional<Hit> Sphere::hit(const Ray& ray) const {
    Vector O = ray.origin();
    Vector D = ray.direction();

    Vector L = O - _centre;
    double a = D.dot(D);
    double b = 2.0 * D.dot(L);
    double c = L.dot(L) - _radius * _radius;

    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return std::nullopt;
    }

    double t1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double t2 = (-b + std::sqrt(discriminant)) / (2.0 * a);

    double t;
    if (t1 > 0.0) {
        t = t1;
    } else if (t2 > 0.0) {
        t = t2;
    } else {
        return std::nullopt;
    }

    Vector point = ray.at(t);
    Vector normal = (1.0 / _radius) * (point - _centre);
    return Hit{t, point, normal, _material};
}
```

**src/geometry/plane.h**
```cpp
#pragma once

#include <optional>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

class Plane : public Shape {
  public:
    Plane(const Vector& point, const Vector& normal, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;

  private:
    Vector _point;
    Vector _normal;
    Material _material;
};
```

**src/geometry/plane.cpp**
```cpp
#include "geometry/plane.h"

Plane::Plane(const Vector& point, const Vector& normal, const Material& material)
    : _point(point), _normal(normal.normalised()), _material(material) {}

std::optional<Hit> Plane::hit(const Ray& ray) const {
    double nDotD = _normal.dot(ray.direction());
    if (nDotD == 0.0) {
        return std::nullopt;
    }

    double t = _normal.dot(_point - ray.origin()) / nDotD;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
```

**src/scene/scene.h**
```cpp
#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "math/vector.h"

class Scene {
  public:
    explicit Scene(const Vector& toLight);

    void add(std::unique_ptr<Shape> shape);

    Vector toLight() const;
    std::optional<Hit> nearestHit(const Ray& ray) const;

  private:
    Vector _toLight;
    std::vector<std::unique_ptr<Shape>> _shapes;
};
```

**src/scene/scene.cpp**
```cpp
#include "scene/scene.h"

#include <utility>

Scene::Scene(const Vector& toLight) : _toLight(toLight.normalised()) {}

void Scene::add(std::unique_ptr<Shape> shape) {
    _shapes.push_back(std::move(shape));
}

Vector Scene::toLight() const { return _toLight; }

std::optional<Hit> Scene::nearestHit(const Ray& ray) const {
    std::optional<Hit> nearest;
    for (const std::unique_ptr<Shape>& shape : _shapes) {
        std::optional<Hit> hit = shape->hit(ray);
        if (hit && (!nearest || hit->t < nearest->t)) {
            nearest = hit;
        }
    }
    return nearest;
}
```

**src/render/trace.h**
```cpp
#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "scene/scene.h"

Colour trace(const Ray& ray, const Scene& scene);
```

**src/render/trace.cpp**
```cpp
#include "render/trace.h"

#include <optional>

#include "geometry/hit.h"

Colour trace(const Ray& ray, const Scene& scene) {
    std::optional<Hit> hit = scene.nearestHit(ray);
    if (!hit) {
        return Colour(0, 0, 0);
    }
    return hit->material.shade(hit->normal, scene.toLight());
}
```

**src/render/camera.h**
```cpp
#pragma once

#include "geometry/ray.h"
#include "image/image.h"
#include "math/vector.h"
#include "scene/scene.h"

class Camera {
  public:
    Camera(const Vector& eye, const Vector& screenCentre, double screenWidth);

    Ray rayThroughPixel(int column, int row, int width, int height) const;
    Image render(const Scene& scene, int width, int height) const;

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

Image Camera::render(const Scene& scene, int width, int height) const {
    Image image(width, height);
    for (int row = 0; row < height; row++) {
        for (int column = 0; column < width; column++) {
            Ray ray = rayThroughPixel(column, row, width, height);
            image.setPixel(column, row, trace(ray, scene));
        }
    }
    return image;
}
```

**src/main.cpp**
```cpp
#include <iostream>
#include <memory>
#include <string>

#include "colour/colour.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "material/material.h"
#include "math/vector.h"
#include "output/png_saver.h"
#include "render/camera.h"
#include "scene/scene.h"

int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);

    Scene scene(Vector(-1, 1, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), Material(Colour(0.8, 0.8, 0.8))));

    Image image = camera.render(scene, 400, 300);

    std::string path = "image.png";
    PngSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
```

## The tests

**tests/colour/test_colour.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "test_helpers.h"

// Compares with plain numbers, not requireColoursEqual: this test checks r(), g() and b() themselves.
TEST_CASE("a colour gives back its r, g and b", "[colour]") {
    Colour colour(1, 0.5, 0);

    REQUIRE(colour.r() == 1);
    REQUIRE(colour.g() == 0.5);
    REQUIRE(colour.b() == 0);
}

TEST_CASE("a number times a colour scales r, g and b", "[colour]") {
    requireColoursEqual(0.5 * Colour(1, 0.5, 0), Colour(0.5, 0.25, 0));
}
```

**tests/material/test_material.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("a surface facing the light gets its whole colour", "[material]") {
    Material material(Colour(1, 0.5, 0));

    Colour colour = material.shade(Vector(0, 0, -1), Vector(0, 0, -1));

    requireColoursEqual(colour, Colour(1, 0.5, 0));
}

TEST_CASE("a surface lit at an angle gets the cosine of that angle", "[material]") {
    Material material(Colour(1, 0.5, 0));

    Colour colour = material.shade(Vector(0, 0, -1), Vector(0.6, 0, -0.8));

    requireColoursEqual(colour, Colour(0.8, 0.4, 0));
}

TEST_CASE("a surface the light grazes is black", "[material]") {
    Material material(Colour(1, 0.5, 0));

    Colour colour = material.shade(Vector(0, 0, -1), Vector(1, 0, 0));

    requireColoursEqual(colour, Colour(0, 0, 0));
}

TEST_CASE("a surface facing away from the light is black, not negative", "[material]") {
    Material material(Colour(1, 0.5, 0));

    Colour colour = material.shade(Vector(0, 0, -1), Vector(0, 0, 1));

    requireColoursEqual(colour, Colour(0, 0, 0));
}
```

**tests/geometry/test_ray.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "geometry/ray.h"
#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("a ray gives back its origin and direction", "[ray]") {
    Ray ray(Vector(1, 2, 3), Vector(3, 4, 0));

    requireVectorsEqual(ray.origin(), Vector(1, 2, 3));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}

TEST_CASE("a ray at t is origin + t times direction", "[ray]") {
    Ray ray(Vector(0, 8, 0), Vector(3, -4, 0));

    requireVectorsEqual(ray.at(0), Vector(0, 8, 0));
    requireVectorsEqual(ray.at(2), Vector(6, 0, 0));
}
```

**tests/geometry/test_sphere.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <optional>

#include "colour/colour.h"
#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("a ray through the centre of a sphere hits it head on", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0)));

    std::optional<Hit> hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 4));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(1, 0, 0));
}

TEST_CASE("a ray through the side of a sphere hits it at an angle", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(3, 0, 9), 5, Material(Colour(1, 0, 0)));

    std::optional<Hit> hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(-0.6, 0, -0.8));
}

TEST_CASE("a ray that starts inside a sphere hits it on the far side", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, 1), 5, Material(Colour(1, 0, 0)));

    std::optional<Hit> hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(7, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 6));
    requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}

TEST_CASE("a ray that passes beside a sphere misses it", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0)));

    REQUIRE_FALSE(sphere.hit(ray).has_value());
}

TEST_CASE("a sphere behind the ray's origin is missed", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, -11), 5, Material(Colour(1, 0, 0)));

    REQUIRE_FALSE(sphere.hit(ray).has_value());
}
```

**tests/geometry/test_plane.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <optional>

#include "colour/colour.h"
#include "geometry/hit.h"
#include "geometry/plane.h"
#include "geometry/ray.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

// The floor and the line 3x + 4y = 24 of the domain model, in 3D, with z = 0.
TEST_CASE("a ray going down hits the floor", "[plane]") {
    Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), Material(Colour(0, 1, 0)));
    Ray ray(Vector(0, 8, 0), Vector(3, -4, 0));

    std::optional<Hit> hit = floor.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2, tolerance));
    requireVectorsEqual(hit->point, Vector(6, 0, 0));
    requireVectorsEqual(hit->normal, Vector(0, 1, 0));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("a plane gives a unit normal, even when it was made with a longer one", "[plane]") {
    Plane plane(Vector(8, 0, 0), Vector(3, 4, 0), Material(Colour(0, 1, 0)));
    Ray ray(Vector(-8, 0, 0), Vector(4, 3, 0));

    std::optional<Hit> hit = plane.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 6, 0));
    requireVectorsEqual(hit->normal, Vector(0.6, 0.8, 0));
}

TEST_CASE("a ray parallel to a plane misses it", "[plane]") {
    Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), Material(Colour(0, 1, 0)));
    Ray ray(Vector(0, 8, 0), Vector(5, 0, 0));

    REQUIRE_FALSE(floor.hit(ray).has_value());
}

TEST_CASE("a plane behind the ray's origin is missed", "[plane]") {
    Plane floor(Vector(0, 0, 0), Vector(0, 1, 0), Material(Colour(0, 1, 0)));
    Ray ray(Vector(0, 8, 0), Vector(3, 4, 0));

    REQUIRE_FALSE(floor.hit(ray).has_value());
}
```

**tests/scene/test_scene.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <memory>
#include <optional>

#include "colour/colour.h"
#include "geometry/hit.h"
#include "geometry/plane.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "math/vector.h"
#include "scene/scene.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("a scene keeps the direction towards the light as a unit vector", "[scene]") {
    Scene scene(Vector(0, 3, -4));

    requireVectorsEqual(scene.toLight(), Vector(0, 0.6, -0.8));
}

// The ray hits the red sphere at t = 5. A blue wall at z = 2 is hit at t = 3, one at z = 20 at t = 21.
TEST_CASE("the nearest hit wins, when it is the shape added last", "[scene]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 2), Vector(0, 0, -1), Material(Colour(0, 0, 1))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = scene.nearestHit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(3, tolerance));
    requireColoursEqual(hit->material.colour(), Colour(0, 0, 1));
}

TEST_CASE("the nearest hit wins, when it is the shape added first", "[scene]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, 0, 20), Vector(0, 0, -1), Material(Colour(0, 0, 1))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    std::optional<Hit> hit = scene.nearestHit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
    requireColoursEqual(hit->material.colour(), Colour(1, 0, 0));
}

TEST_CASE("a ray that misses every shape hits nothing", "[scene]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    REQUIRE_FALSE(scene.nearestHit(ray).has_value());
}
```

**tests/render/test_trace.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include <memory>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "material/material.h"
#include "math/vector.h"
#include "render/trace.h"
#include "scene/scene.h"
#include "test_helpers.h"

TEST_CASE("trace gives the whole colour when the light comes from the eye", "[trace]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    requireColoursEqual(trace(ray, scene), Colour(1, 0, 0));
}

TEST_CASE("trace shades the sphere with the light at an angle", "[trace]") {
    Scene scene(Vector(0.6, 0, -0.8));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    requireColoursEqual(trace(ray, scene), Colour(0.8, 0, 0));
}

TEST_CASE("trace uses the normal where the ray hits", "[trace]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(3, 0, 9), 5, Material(Colour(1, 0, 0))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    requireColoursEqual(trace(ray, scene), Colour(0.8, 0, 0));
}

TEST_CASE("trace gives black when the ray misses", "[trace]") {
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(6, 0, 9), 5, Material(Colour(1, 0, 0))));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));

    requireColoursEqual(trace(ray, scene), Colour(0, 0, 0));
}
```

**tests/render/test_camera.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <vector>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "material/material.h"
#include "math/vector.h"
#include "render/camera.h"
#include "scene/scene.h"
#include "test_helpers.h"

// The one pixel of a 1 by 1 image is the centre of the screen.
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

// A grid 5 wide and 3 high, on a screen 5 wide: one pixel is 1 across.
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
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 6), 5, Material(Colour(1, 0, 0))));

    Image image = camera.render(scene, 5, 3);

    REQUIRE(image.width() == 5);
    REQUIRE(image.height() == 3);
}

// The sun is behind the eye. 'O' faces it, and '#' is at the 3-4-5 angle: a cosine of 0.8.
TEST_CASE("render shades the pixels whose ray hits the sphere: a plus", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 5);
    Scene scene(Vector(0, 0, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 6), 5, Material(Colour(1, 0, 0))));

    Image image = camera.render(scene, 5, 3);

    std::vector<std::string> expected = {
        "..#..",
        ".#O#.",
        "..#..",
    };
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 5; column++) {
            if (expected[row][column] == 'O') {
                requireColoursEqual(image.pixel(column, row), Colour(1, 0, 0));
            } else if (expected[row][column] == '#') {
                requireColoursEqual(image.pixel(column, row), Colour(0.8, 0, 0));
            } else {
                requireColoursEqual(image.pixel(column, row), Colour(0, 0, 0));
            }
        }
    }
}
```

## The build files

In `CMakeLists.txt`, `raytracer_core` gains three sources:

**CMakeLists.txt**
```cmake
# All real code lives in a library so that tests and the app share it.
add_library(raytracer_core
  src/math/vector.cpp
  src/colour/colour.cpp
  src/material/material.cpp
  src/geometry/ray.cpp
  src/geometry/sphere.cpp
  src/geometry/plane.cpp
  src/scene/scene.cpp
  src/render/camera.cpp
  src/render/trace.cpp
  src/image/image.cpp
  src/output/png_saver.cpp)
target_include_directories(raytracer_core PUBLIC src)
target_link_libraries(raytracer_core PRIVATE raytracer_warnings lodepng)
```

And the test target gains three files:

**tests/CMakeLists.txt**
```cmake
# Add new test files to this list as you write them.
add_executable(raytracer_tests
  test_helpers.cpp
  colour/test_colour.cpp
  material/test_material.cpp
  geometry/test_ray.cpp
  geometry/test_sphere.cpp
  geometry/test_plane.cpp
  scene/test_scene.cpp
  math/test_vector.cpp
  render/test_camera.cpp
  render/test_trace.cpp
  image/test_image.cpp
  output/test_png_saver.cpp
)
target_include_directories(raytracer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(raytracer_tests PRIVATE raytracer_core raytracer_warnings lodepng Catch2::Catch2WithMain)
```

## Check that your tests catch mistakes

Green only proves what the tests check. Make each change below by hand, one at a time, run `make test`, then undo it. With the files on this page, these are the tests that fail:

| Change | Tests that fail |
| --- | --- |
| `shade` without `std::max` | Only "facing away": −1 instead of 0. Grazing gives 0 either way |
| `operator*` scales r only | The Colour test, and three of the four Material tests: g stays 0.5 |
| The sphere's normal not divided by the radius | The three sphere hits with a normal, the three lit `trace` tests, and the plus |
| `Ray::at` with a minus | `at`, the sphere hits, the floor, the tilted plane, the three lit `trace` tests and the plus |
| The sphere ignores t2, the far side | Only "a ray that starts inside a sphere". Before the review, nothing |
| Plane without `if (t <= 0.0)` | Only "behind" |
| Plane's normal not normalised | Only the tilted plane: (3, 4, 0) instead of (0.6, 0.8, 0). t is still 2: the length of n cancels out |
| `>` instead of `<` in `nearestHit` | Both scene tests with two shapes |
| `nearestHit` keeps the first hit | Only the test where the nearer shape comes second |
| Scene doesn't normalise toLight | Only "a scene keeps the direction towards the light as a unit vector" |
| `trace` with the sun fixed at (0, 0, −1) | Only "the light at an angle" |
| Plane without the parallel check | **Nothing.** In the parallel test, n·(Q − O) = −8, and −8 / 0 is −∞ for doubles in C++, so `t <= 0.0` catches it |

The last row is a puzzle: which test would catch a plane without its parallel check? Think of a ray that runs parallel to the floor, below it.

If one of your changes stays green, look for the test that should have caught it, and ask why it didn't.
