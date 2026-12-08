# 0010 — Use nlohmann/json for Scene File Parsing

## Status

Accepted

## Context

The partner studio describes its sets in JSON scene files (`client/set-1/set.json`) so scenes can be edited and rendered without recompiling `main.cpp` (issue #6, branch `feat/json-scene`). We need a C++ JSON library for `SceneLoader` (`src/io/scene_loader.cpp`).

As with `LodePNG` ([ADR 0006](0006-lodepng.md)) and `stb_image_write` ([ADR 0008](0008-stb-image-write-jpeg.md)), our constraints are:
1. **Permissive open-source licence** compatible with our MIT licence.
2. **Zero external system dependencies** so `make build` and `make test` work identically in the dev container, CI, and native machines via CMake `FetchContent` pinned to an exact tag/commit hash.
3. **Encapsulation in `src/io/`** so core rendering, geometry, and material headers remain independent of any third-party JSON library.

Alternatives considered:

- **`RapidJSON`** — MIT licence, very fast and header-only, but exposes a verbose, low-level DOM/SAX API with manual type checks and awkward error handling for nested scene objects.
- **`simdjson`** — Apache-2.0 licence, ultra-fast SIMD parser, but read-only (cannot serialize JSON if we later need it for run reports or protocol messages) and adds complexity aimed at multi-megabyte streams rather than small scene files.
- **`nlohmann/json`** — MIT licence, widely adopted header-only C++ library, fetches cleanly via CMake `FetchContent` (pinned to tag `v3.11.3` with `JSON_BuildTests OFF`), provides an idiomatic C++20 API (`at()`, `contains()`, `value()`, explicit exceptions on malformed input or missing fields), and supports both parsing and serialization.

## Decision

Use **`nlohmann/json`** (fetched via CMake `FetchContent` from `https://github.com/nlohmann/json.git` pinned to `v3.11.3` with `JSON_BuildTests OFF`) linked `PRIVATE` to `raytracer_core`. Include `<nlohmann/json.hpp>` only inside `.cpp` implementation files (`src/io/scene_loader.cpp`), never in public `.h` headers.

## Consequences

**Positive:**
- **Zero external system dependencies:** Header-only library fetched and pinned in `CMakeLists.txt`, working offline after `make build`.
- **Clean, safe parsing:** `.at()` and `.contains()` make missing-field checks and clear `std::runtime_error` messages straightforward.
- **MIT licence & reusability:** Compatible with the project licence and usable later for JSON run reports or protocol messages if needed.
- **Isolated dependency:** Core raytracer headers (`Scene`, `Camera`, `Shape`, `Material`) stay decoupled from `nlohmann::json`.

**Negative:**
- **Heavier header compilation:** `<nlohmann/json.hpp>` increases compile time for translation units that include it (mitigated by keeping it out of `.h` files).
- **Slower than `simdjson` on huge inputs:** Negligible for kilobyte-sized scene descriptions, since parsing runs once per render.
- **Additional `FetchContent` dependency:** Requires an active network connection during the initial `cmake` configure step (`make build`), before offline execution.
