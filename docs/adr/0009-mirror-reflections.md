# 0009 — Mirror Reflections: Reflectivity on Material, Bounded Recursion in Scene

## Status

Accepted

## Context

The client wants mirrors (feature `feat/reflections`). A reflective surface needs three things: a per-material amount of reflection, a way for `Scene` to follow the bounced ray, and a guarantee that the recursion stops (two facing mirrors would otherwise bounce forever).

The group interface contract asked for `Scene(..., unsigned int maxReflections = 0)`. `Scene` already takes three constructor parameters (`light`, `background`, `ambient`) and [AGENTS.md](../../AGENTS.md) caps functions at three parameters.

Alternatives considered:

- **A `ReflectiveShader` class wrapping another material** — keeps `Material` untouched, but every shader would need a wrapper and `Scene` would have to detect it with a cast.
- **A `bool isMirror()` on `Material`** — simpler, but a mirror is rarely 100 %: a glossy floor reflects only part of the light, so a number is needed, not a flag.
- **Fourth constructor parameter or a `SceneSettings` parameter object** — matches the contract, but breaks the three-parameter rule or adds a class for one value.
- **A `setMaxReflections` setter** — `Scene` is already mutated through `addShape`, and the existing constructor stays valid.

## Decision

1. `Material` gains `[[nodiscard]] virtual double reflectivity() const`, returning `0.0` by default (`FlatShader` is unchanged). `LambertShader` accepts an optional reflectivity in `[0, 1]`, clamped.
2. `Vector::reflect(normal)` returns `D - 2 (D.N) N` for a unit-length normal.
3. `Scene::trace(const Ray&, unsigned int depth = 0)` returns the local colour (ambient + diffuse + shadow) when `reflectivity <= 0` or `depth >= maxReflections`. Otherwise it traces the bounced ray from the hit point with `depth + 1` and returns `local * (1 - r) + reflected * r`.
4. The direction is normalised before reflecting, because `Ray` does not normalise it.
5. A bounced ray that hits nothing returns the scene background. At the depth limit the local colour is returned unblended.
6. `maxReflections` is set with `Scene::setMaxReflections(unsigned int)`, default `0` (reflections off).

## Consequences

**Positive:**
- Existing code compiles unchanged (`depth` defaults to `0`, `maxReflections` to `0`) and existing images are identical.
- `Scene` only depends on the `Material` abstraction (Open/Closed): new shaders can be reflective without touching `Scene`.
- Recursion always ends, even between two perfect mirrors, with a cost bounded by `maxReflections`.
- Self-intersection is already prevented by the `t > 1e-4` rule in every shape.

**Negative:**
- Deviates from the group contract (setter instead of a constructor parameter); teammates must call `setMaxReflections` to enable mirrors.
- With `r = 1` the local colour, including its shadow, is dropped entirely: a perfect mirror shows only what it reflects.
- Reflected colours are not attenuated by distance, and `Scene::trace` is now recursive.
- The blend, the background colour and the depth-limit colour are rendering rules: two workers must apply the same ones to produce identical pixels, so they are proposed to RFC part 02.