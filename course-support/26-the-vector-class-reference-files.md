> **Section:** NEW | **Page 26/43:** Reference files | **URL:** https://learn.glassworks.tech/raytracer/the-vector-class/reference-files

# Reference files

> **TL;DR**
> These are the files at the end of the [step by step](/raytracer/the-vector-class/step-by-step), from our own run. Use them to compare with your project, or to get unstuck. We built them and ran their tests in the dev container.

Your AI will choose different names, and split the tests differently. That's fine, as long as you can explain every line, and your tests use the same numbers. Copying these files gets you working code, not an understanding of it.

To use them, put each file at the path in its title, from the root of your project, then run `make test` in the container. You should see `100% tests passed`.

## The Vector class

**src/math/vector.h**
```cpp
#pragma once

class Vector {
  public:
    Vector(double x, double y, double z);

    double x() const;
    double y() const;
    double z() const;

    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;

    double dot(const Vector& other) const;
    double length() const;
    Vector normalised() const;

  private:
    double _x;
    double _y;
    double _z;
};

Vector operator*(double t, const Vector& v);
```

**src/math/vector.cpp**
```cpp
#include "math/vector.h"

#include <cmath>

Vector::Vector(double x, double y, double z) : _x(x), _y(y), _z(z) {}

double Vector::x() const { return _x; }
double Vector::y() const { return _y; }
double Vector::z() const { return _z; }

Vector Vector::operator+(const Vector& other) const {
    return Vector(_x + other._x, _y + other._y, _z + other._z);
}

Vector Vector::operator-(const Vector& other) const {
    return Vector(_x - other._x, _y - other._y, _z - other._z);
}

double Vector::dot(const Vector& other) const {
    return _x * other._x + _y * other._y + _z * other._z;
}

double Vector::length() const {
    return std::sqrt(dot(*this));
}

Vector Vector::normalised() const {
    return (1.0 / length()) * (*this);
}

Vector operator*(double t, const Vector& v) {
    return Vector(t * v.x(), t * v.y(), t * v.z());
}
```

**tests/math/test_vector.cpp**
```cpp
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "math/vector.h"

using Catch::Matchers::WithinAbs;

const double tolerance = 1e-9;

static void requireVectorsEqual(const Vector& actual, const Vector& expected) {
    REQUIRE_THAT(actual.x(), WithinAbs(expected.x(), tolerance));
    REQUIRE_THAT(actual.y(), WithinAbs(expected.y(), tolerance));
    REQUIRE_THAT(actual.z(), WithinAbs(expected.z(), tolerance));
}

TEST_CASE("a + b adds each component", "[vector]") {
    requireVectorsEqual(Vector(3, 4, 0) + Vector(4, -3, 0), Vector(7, 1, 0));
    requireVectorsEqual(Vector(3, 4, 1) + Vector(4, -3, 2), Vector(7, 1, 3));
}

TEST_CASE("a - b subtracts each component", "[vector]") {
    requireVectorsEqual(Vector(4, 5, 0) - Vector(1, 1, 0), Vector(3, 4, 0));
    requireVectorsEqual(Vector(4, 5, 6) - Vector(1, 1, 2), Vector(3, 4, 4));
}

TEST_CASE("t * v scales each component", "[vector]") {
    requireVectorsEqual(2.0 * Vector(3, -4, 1), Vector(6, -8, 2));
}

TEST_CASE("O + t * D gives the point on the ray at t", "[vector]") {
    Vector O(0, 8, 0);
    Vector D(3, -4, 0);
    double t = 2;

    requireVectorsEqual(O + t * D, Vector(6, 0, 0));
}

TEST_CASE("dot multiplies in pairs, then adds", "[vector]") {
    REQUIRE(Vector(3, 4, 0).dot(Vector(4, 3, 0)) == 24);
    REQUIRE(Vector(3, 4, 0).dot(Vector(4, -3, 0)) == 0);
    REQUIRE(Vector(3, 4, 12).dot(Vector(4, 3, 1)) == 36);
}

TEST_CASE("length follows Pythagoras", "[vector]") {
    REQUIRE(Vector(3, -4, 0).length() == 5);
    REQUIRE(Vector(3, 4, 12).length() == 13);
}

TEST_CASE("normalised keeps the direction and gives length 1", "[vector]") {
    requireVectorsEqual(Vector(3, -4, 0).normalised(), Vector(0.6, -0.8, 0));
    REQUIRE_THAT(Vector(3, 4, 12).normalised().length(), WithinAbs(1, tolerance));
}
```

`dot` and `length` can keep `==`: their values are whole numbers, computed exactly, and `std::sqrt` of a perfect square is exact.

Two lines change in the build files. `src/` is already an include folder, so `#include "math/vector.h"` works without any other change:

**CMakeLists.txt**
```cmake
add_library(raytracer_core src/greeting.cpp src/math/vector.cpp)
```

**tests/CMakeLists.txt**
```cmake
add_executable(raytracer_tests
  test_greeting.cpp
  math/test_vector.cpp
)
```

## For AI assistants

These sections go at the end of `AGENTS.md`, after the ones from the project setup:

**AGENTS.md**
```markdown
## How we work

- Test-driven development: write a failing test first, then only enough code to make it pass.
- Expected values in tests come from the maths, not from running the code. If a test fails, ask me before changing what it expects.
- One small step at a time. Do only what I ask for, nothing more.
- Keep the C++ simple. No advanced features unless I ask for them.
- Do not build or run anything on the host. The commands above run in the dev container.

## Source layout

New classes go in the folder of their concept, under `src/`, and their tests in the matching folder under `tests/`.
```

## An example ADR

Here is ours for the project structure, so you can see the expected length and tone. Your number depends on how many ADRs you already have. Write your own reasons, and don't copy it.

**docs/adr/0006-folder-per-concept.md**
```markdown
# 6. One folder per concept

## Context

All our code sits in one flat `src/` folder, and all our tests in one flat `tests/` folder. That's fine for two or three classes, but a ray tracer will grow many: vectors, rays, shapes, materials, cameras, images. In one folder, they would be hard to tell apart, and it would not be clear which test file belongs to which class.

We want to find a class, and its tests, from its concept. We want to do this now, while there is only one class to move.

## Decision

Each concept gets its own folder under `src/`, holding its headers and sources. For example, `Vector` lives in `src/math/vector.h` and `src/math/vector.cpp`.

The tests mirror this layout: the tests for `src/math/vector.cpp` live in `tests/math/test_vector.cpp`.

Includes always start from `src/`, for example `#include "math/vector.h"`.

## Status

Accepted

## Consequences

- A class, and its tests, are found from the folder of their concept.
- An include line shows where a header comes from.
- Moving a file means changing the CMake lists, the includes that name it and the matching test.
- Someone has to decide which concept a class belongs to, and a folder with a single file can look like overkill at first.
- Nothing separates the public parts of a folder from its private parts.

## Left out for now

- **Namespaces**, such as `raytracer::Vector`. Worth it when two classes want the same name, or when other studios use our code inside theirs.
- **One library per folder.** Worth it when we want the build to stop one folder from depending on another, or when build times grow.
- **A separate `include/` folder** for public headers. Worth it when we ship the ray tracer as a library, and need to say which headers are public.
```
