# 0008 — Use stb_image_write for JPEG Image Encoding

## Status

Accepted

## Context

The studio's screening room preview tool only opens JPEG files, so the raytracer must now export scenes as JPEG images behind our existing `ImageSaver` interface without modifying `Image` or `PngSaver`.

As with LodePNG in [ADR 0006](0006-lodepng.md), our constraints remain:
1. **100% open source and permissive** (compatible with our MIT licence and partner studio contributions).
2. **Zero external system dependencies** so `make build` and `make test` work identically in the dev container, CI, and native developer machines.
3. **Isolated behind `ImageSaver`** (Adapter pattern) so no core rendering code depends on third-party headers.

Alternatives considered:

- **`libjpeg-turbo` / `libjpeg`** — Fast, industry-standard C library, but requires installing or building an external native library (and NASM/YASM for SIMD) across every machine and container.
- **`TooJpeg`** — Single-file C++ JPEG encoder under the zlib licence with zero dependencies, but provides only encoding (requiring a second library to decode and verify JPEG files in unit tests).
- **`stb_image_write` (from `nothings/stb`)** — Dual-licensed **MIT / Public Domain**, zero external dependencies, single header (`stb_image_write.h`) supporting `stbi_write_jpg` with configurable quality, and lives in the same repository as `stb_image.h`, allowing unit tests to read back and verify the written JPEG dimensions and pixels.

## Decision

Use **`stb_image_write.h`** (fetched via CMake `FetchContent` from `https://github.com/nothings/stb.git` as an `INTERFACE` target linked `PRIVATE` to `raytracer_core`), wrapped exclusively inside `JpegSaver` (`src/io/jpeg_saver.cpp`) implementing `ImageSaver`. Use `stb_image.h` in `tests/io/test_jpeg_saver.cpp` to decode and verify the generated JPEG file.

## Consequences

**Positive:**
- **Zero external dependencies:** Header-only library fetched automatically by CMake; works out of the box in the dev container and CI.
- **Permissive MIT / Public Domain licence:** Free for commercial studio use and open-source partner contributions.
- **End-to-end testability:** `stb_image.h` comes from the same repository, letting our unit test decode the written JPEG and verify its dimensions and pixel values.
- **Zero changes to existing PNG code:** `PngSaver` and `LodePNG` remain untouched behind `ImageSaver`.

**Negative:**
- Uses a C-style API (`stbi_write_jpg` returning `0` on failure without a detailed error string) and requires `#define STB_IMAGE_WRITE_IMPLEMENTATION` in exactly one `.cpp` file (`jpeg_saver.cpp`).
- Produces slightly larger JPEG files than `libjpeg-turbo` at the same quality level, which is acceptable for screening-room previews.
