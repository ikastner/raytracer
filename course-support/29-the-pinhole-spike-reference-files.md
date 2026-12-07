> **Section:** NEW | **Page 29/43:** Reference files | **URL:** https://learn.glassworks.tech/raytracer/the-pinhole-spike/reference-files

# Reference files

> **TL;DR**
> These are the files at the end of the [step by step](/raytracer/the-pinhole-spike/step-by-step), from our own run. Use them to compare with your project, or to get unstuck. We built them in the dev container, with no warnings: 18 tests pass, and `make run` prints `(1, 0, 0)`.

Your AI will choose different names, and split the tests differently. That's fine, as long as you can explain every line, and your tests use the same numbers. Copying these files gets you working code, not an understanding of it.

To use them, put each file at the path in its title, from the root of your project, then run `make test` in the container. `src/math/vector.h` and `src/math/vector.cpp` haven't changed since [the Vector class](/raytracer/the-vector-class/reference-files).

## The numbers

Every case uses the camera's ray, O = (0, 0, −1) and D = (0, 0, 1), and a sphere of radius 5, unless the row says otherwise. D has length 1, so a = 1, and t is also the distance from the eye.

| What | Case | Expected | Worked out |
| --- | --- | --- | --- |
| Colour | Colour(1, 0.5, 0) | r 1, g 0.5, b 0 | Stored, not calculated. 0.5 is exact in binary |
| Ray | Ray((1, 2, 3), (3, 4, 0)) | origin (1, 2, 3), direction (3, 4, 0) | Stored |
| Camera | eye (0, 0, −1), screen centre (0, 0, 0) | origin (0, 0, −1), direction (0, 0, 1) | D = pixel − eye |
| Camera | eye (1, 2, −1), screen centre (4, 6, −1) | origin (1, 2, −1), direction (3, 4, 0) | The 3-4-5 triangle |
| Sphere | centre (0, 0, 9) | hit | L = (0, 0, −10), b = −20, c = 75, Δ = 100, t = 5 or 15 |
| Sphere | centre (3, 0, 9) | hit | L = (−3, 0, −10), b = −20, c = 84, Δ = 64, t = 6 or 14 |
| Sphere | centre (6, 0, 9) | miss | L = (−6, 0, −10), b = −20, c = 111, Δ = −44 |
| Sphere | centre (0, 0, −11) | miss | L = (0, 0, 10), b = 20, c = 75, Δ = 100, t = −5 or −15 |
| trace | centre (0, 0, 9), red | (1, 0, 0) | A hit |
| trace | centre (6, 0, 9), red | (0, 0, 0) | A miss |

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
```

**src/colour/colour.cpp**
```cpp
#include "colour/colour.h"

Colour::Colour(double r, double g, double b) : _r(r), _g(g), _b(b) {}

double Colour::r() const { return _r; }
double Colour::g() const { return _g; }
double Colour::b() const { return _b; }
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
```

**src/geometry/sphere.h**
```cpp
#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "math/vector.h"

class Sphere {
  public:
    Sphere(const Vector& centre, double radius, const Colour& colour);

    Colour colour() const;
    bool isHitBy(const Ray& ray) const;

  private:
    Vector _centre;
    double _radius;
    Colour _colour;
};
```

**src/geometry/sphere.cpp**
```cpp
#include "geometry/sphere.h"

#include <cmath>

Sphere::Sphere(const Vector& centre, double radius, const Colour& colour)
    : _centre(centre), _radius(radius), _colour(colour) {}

Colour Sphere::colour() const { return _colour; }

bool Sphere::isHitBy(const Ray& ray) const {
    Vector O = ray.origin();
    Vector D = ray.direction();
    Vector C = _centre;

    Vector L = O - C;
    double a = D.dot(D);
    double b = 2.0 * D.dot(L);
    double c = L.dot(L) - _radius * _radius;

    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return false;
    }

    double t1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double t2 = (-b + std::sqrt(discriminant)) / (2.0 * a);
    return t1 > 0.0 || t2 > 0.0;
}
```

**src/render/camera.h**
```cpp
#pragma once

#include "geometry/ray.h"
#include "math/vector.h"

class Camera {
  public:
    Camera(const Vector& eye, const Vector& screenCentre);

    Ray rayThroughCentre() const;

  private:
    Vector _eye;
    Vector _screenCentre;
};
```

**src/render/camera.cpp**
```cpp
#include "render/camera.h"

Camera::Camera(const Vector& eye, const Vector& screenCentre)
    : _eye(eye), _screenCentre(screenCentre) {}

Ray Camera::rayThroughCentre() const {
    return Ray(_eye, _screenCentre - _eye);
}
```

**src/render/trace.h**
```cpp
#pragma once

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"

Colour trace(const Ray& ray, const Sphere& sphere);
```

**src/render/trace.cpp**
```cpp
#include "render/trace.h"

Colour trace(const Ray& ray, const Sphere& sphere) {
    if (sphere.isHitBy(ray)) {
        return sphere.colour();
    }
    return Colour(0, 0, 0);
}
```

**src/main.cpp**
```cpp
#include <iostream>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "render/camera.h"
#include "render/trace.h"

int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0));
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    Ray ray = camera.rayThroughCentre();
    Colour pixel = trace(ray, sphere);

    std::cout << "(" << pixel.r() << ", " << pixel.g() << ", " << pixel.b() << ")\n";
    return 0;
}
```

## The tests

The helpers are shared by every test file.

**tests/test_helpers.h**
```cpp
#pragma once

#include "colour/colour.h"
#include "math/vector.h"

extern const double tolerance;

void requireVectorsEqual(const Vector& actual, const Vector& expected);
void requireColoursEqual(const Colour& actual, const Colour& expected);
```

**tests/test_helpers.cpp**
```cpp
#include "test_helpers.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using Catch::Matchers::WithinAbs;

const double tolerance = 1e-9;

void requireVectorsEqual(const Vector& actual, const Vector& expected) {
    REQUIRE_THAT(actual.x(), WithinAbs(expected.x(), tolerance));
    REQUIRE_THAT(actual.y(), WithinAbs(expected.y(), tolerance));
    REQUIRE_THAT(actual.z(), WithinAbs(expected.z(), tolerance));
}

void requireColoursEqual(const Colour& actual, const Colour& expected) {
    REQUIRE_THAT(actual.r(), WithinAbs(expected.r(), tolerance));
    REQUIRE_THAT(actual.g(), WithinAbs(expected.g(), tolerance));
    REQUIRE_THAT(actual.b(), WithinAbs(expected.b(), tolerance));
}
```

**tests/colour/test_colour.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"

// Compares with plain numbers, not requireColoursEqual: this test checks r(), g() and b() themselves.
TEST_CASE("a colour gives back its r, g and b", "[colour]") {
    Colour colour(1, 0.5, 0);

    REQUIRE(colour.r() == 1);
    REQUIRE(colour.g() == 0.5);
    REQUIRE(colour.b() == 0);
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
```

**tests/geometry/test_sphere.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("a ray through the centre of a sphere hits it", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    REQUIRE(sphere.isHitBy(ray));
}

TEST_CASE("a ray through the side of a sphere hits it", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(3, 0, 9), 5, Colour(1, 0, 0));

    REQUIRE(sphere.isHitBy(ray));
}

TEST_CASE("a ray that passes beside a sphere misses it", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(6, 0, 9), 5, Colour(1, 0, 0));

    REQUIRE_FALSE(sphere.isHitBy(ray));
}

TEST_CASE("a sphere behind the ray's origin is missed", "[sphere]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, -11), 5, Colour(1, 0, 0));

    REQUIRE_FALSE(sphere.isHitBy(ray));
}

TEST_CASE("a sphere gives back its colour", "[sphere]") {
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0.5, 0));

    requireColoursEqual(sphere.colour(), Colour(1, 0.5, 0));
}
```

**tests/render/test_camera.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "geometry/ray.h"
#include "math/vector.h"
#include "render/camera.h"
#include "test_helpers.h"

TEST_CASE("the camera's ray goes from the eye to the screen centre", "[camera]") {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0));

    Ray ray = camera.rayThroughCentre();

    requireVectorsEqual(ray.origin(), Vector(0, 0, -1));
    requireVectorsEqual(ray.direction(), Vector(0, 0, 1));
}

TEST_CASE("the camera's ray has direction screen centre - eye", "[camera]") {
    Camera camera(Vector(1, 2, -1), Vector(4, 6, -1));

    Ray ray = camera.rayThroughCentre();

    requireVectorsEqual(ray.origin(), Vector(1, 2, -1));
    requireVectorsEqual(ray.direction(), Vector(3, 4, 0));
}
```

**tests/render/test_trace.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>

#include "colour/colour.h"
#include "geometry/ray.h"
#include "geometry/sphere.h"
#include "math/vector.h"
#include "render/trace.h"
#include "test_helpers.h"

TEST_CASE("trace gives the sphere's colour when the ray hits it", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    requireColoursEqual(trace(ray, sphere), Colour(1, 0, 0));
}

TEST_CASE("trace gives black when the ray misses the sphere", "[trace]") {
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    Sphere sphere(Vector(6, 0, 9), 5, Colour(1, 0, 0));

    requireColoursEqual(trace(ray, sphere), Colour(0, 0, 0));
}
```

`tests/math/test_vector.cpp` keeps its test cases. Only its top changes: the helper and the tolerance are gone, and it includes the new header. It still uses `WithinAbs` directly, in the normalise test.

**tests/math/test_vector.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

// The test cases from the Vector class follow, unchanged.
```

## The build files

`greeting` is gone from both. The `target_include_directories` line lets any test file write `#include "test_helpers.h"`.

**CMakeLists.txt**
```cmake
add_library(raytracer_core
  src/math/vector.cpp
  src/colour/colour.cpp
  src/geometry/ray.cpp
  src/geometry/sphere.cpp
  src/render/camera.cpp
  src/render/trace.cpp)
```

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
)
target_include_directories(raytracer_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
```

## Check that your tests catch mistakes

Green only proves what the tests check. Make each change below by hand, one at a time, run `make test`, then undo it. With the files on this page, these are the tests that fail:

| Change | Tests that fail |
| --- | --- |
| `_eye - _screenCentre` in `rayThroughCentre` | Both camera tests |
| `_radius` instead of `_radius * _radius` | The sphere at (3, 0, 9) |
| `return discriminant >= 0.0;` instead of checking t | The sphere behind the eye |
| `trace` always returns the sphere's colour | trace's miss |
| `_r(g), _g(r)` in Colour's constructor | Colour's test only |
| `_origin(direction), _direction(origin)` in Ray's constructor | 7: Ray's, both camera tests, three sphere tests and trace's hit. The swapped ray starts at (0, 0, 1) and looks the other way |

If one of your changes stays green, look for the test that should have caught it, and ask why it didn't.
