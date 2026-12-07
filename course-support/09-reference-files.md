> **Section:** MILESTONE 1 | **Page 9/22:** Reference files | **URL:** https://learn.glassworks.tech/raytracer/project-setup/reference-files

# Reference files

> **[TIP: TL;DR]**
> This is a complete setup that works: the result of steps 2 to 6 of the [step by step](https://learn.glassworks.tech/raytracer/project-setup/step-by-step), from our own run. Use it to compare with your project, or to get unstuck. We built it and ran its tests in the dev container, on both ARM and x86-64.

Copying these files gets you a working project, but not an understanding of it. You still need to be able to explain every choice, and the ADRs have to give your own reasons.

To use them, create each file at the path in its title, from the root of your project. Then open the project in its dev container and run:

```bash
make run
make test
```

You should see:

```text
Hello, World!
```

```text
100% tests passed, 0 tests failed out of 2
```

## The dev container

Open the project in the container after adding these. See [step 2](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-2-send-your-first-request).

```dockerfile (.devcontainer/Dockerfile)
FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04

RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends \
        cmake clang clangd clang-format gdb git \
    && rm -rf /var/lib/apt/lists/*
```

```json (.devcontainer/devcontainer.json)
{
  "name": "Raytracer (C++)",
  "build": { "dockerfile": "Dockerfile" },
  "postCreateCommand": "cmake --preset unix-debug",
  "customizations": {
    "vscode": {
      "extensions": [
        "ms-vscode.cmake-tools",
        "llvm-vs-code-extensions.vscode-clangd",
        "vadimcn.vscode-lldb"
      ],
      "settings": {
        "cmake.useCMakePresets": "always"
      }
    }
  }
}
```

## The build

```cmake (CMakeLists.txt)
cmake_minimum_required(VERSION 3.25)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for clangd / IDE tooling

# Warnings: one place, applied to our own targets only.
add_library(raytracer_warnings INTERFACE)
if(MSVC)
  target_compile_options(raytracer_warnings INTERFACE /W4)
else()
  target_compile_options(raytracer_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# All real code lives in a library so that tests and the app share it.
add_library(raytracer_core src/greeting.cpp)
target_include_directories(raytracer_core PUBLIC src)
target_link_libraries(raytracer_core PRIVATE raytracer_warnings)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core raytracer_warnings)

# `run` target: builds the app if needed, then runs it (see the *-run build presets).
add_custom_target(run COMMAND raytracer DEPENDS raytracer USES_TERMINAL)

# Tests
option(RAYTRACER_BUILD_TESTS "Build the unit tests" ON)
if(RAYTRACER_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
```

```json (CMakePresets.json)
{
  "version": 6,
  "cmakeMinimumRequired": { "major": 3, "minor": 25, "patch": 0 },
  "configurePresets": [
    {
      "name": "base",
      "hidden": true,
      "binaryDir": "${sourceDir}/build/${presetName}"
    },
    {
      "name": "unix-debug",
      "displayName": "Linux/macOS Debug",
      "inherits": "base",
      "generator": "Unix Makefiles",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Debug" },
      "condition": { "type": "inList", "string": "${hostSystemName}", "list": ["Linux", "Darwin"] }
    },
    {
      "name": "unix-release",
      "displayName": "Linux/macOS Release",
      "inherits": "base",
      "generator": "Unix Makefiles",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Release" },
      "condition": { "type": "inList", "string": "${hostSystemName}", "list": ["Linux", "Darwin"] }
    },
    {
      "name": "windows",
      "displayName": "Windows (Visual Studio)",
      "inherits": "base",
      "generator": "Visual Studio 17 2022",
      "condition": { "type": "equals", "lhs": "${hostSystemName}", "rhs": "Windows" }
    }
  ],
  "buildPresets": [
    { "name": "unix-debug", "configurePreset": "unix-debug" },
    { "name": "unix-release", "configurePreset": "unix-release" },
    { "name": "windows-debug", "configurePreset": "windows", "configuration": "Debug" },
    { "name": "windows-release", "configurePreset": "windows", "configuration": "Release" },
    { "name": "unix-debug-run", "configurePreset": "unix-debug", "targets": ["run"] },
    { "name": "unix-debug-clean", "configurePreset": "unix-debug", "targets": ["clean"] },
    { "name": "windows-debug-run", "configurePreset": "windows", "configuration": "Debug", "targets": ["run"] },
    { "name": "windows-debug-clean", "configurePreset": "windows", "configuration": "Debug", "targets": ["clean"] }
  ],
  "testPresets": [
    { "name": "unix-debug", "configurePreset": "unix-debug", "output": { "outputOnFailure": true } },
    { "name": "unix-release", "configurePreset": "unix-release", "output": { "outputOnFailure": true } },
    { "name": "windows-debug", "configurePreset": "windows", "configuration": "Debug", "output": { "outputOnFailure": true } },
    { "name": "windows-release", "configurePreset": "windows", "configuration": "Release", "output": { "outputOnFailure": true } }
  ],
  "workflowPresets": [
    {
      "name": "unix-debug",
      "displayName": "Configure, build and test (Linux/macOS Debug)",
      "steps": [
        { "type": "configure", "name": "unix-debug" },
        { "type": "build", "name": "unix-debug" },
        { "type": "test", "name": "unix-debug" }
      ]
    },
    {
      "name": "windows-debug",
      "displayName": "Configure, build and test (Windows Debug)",
      "steps": [
        { "type": "configure", "name": "windows" },
        { "type": "build", "name": "windows-debug" },
        { "type": "test", "name": "windows-debug" }
      ]
    }
  ]
}
```

## The short commands

The commands must be indented with a tab, not spaces.

```makefile (Makefile)
# Shortcuts for Linux, macOS and the dev container. See docs/adr/0004.
# On Windows, use the presets directly (see README).
PRESET ?= unix-debug

.PHONY: build run test clean

build:
	cmake --preset $(PRESET)
	cmake --build --preset $(PRESET)

run: build
	./build/$(PRESET)/raytracer

test: build
	ctest --preset $(PRESET)

clean:
	rm -rf build/$(PRESET)
```

## The program

Almost all the code goes in a library, `raytracer_core`, and `main.cpp` stays tiny. The tests can then exercise the same code that the program runs.

```cpp (src/greeting.h)
#pragma once

#include <string>

// Returns a greeting for the given name, e.g. "Hello, World!".
std::string greeting(const std::string& name = "World");
```

```cpp (src/greeting.cpp)
#include "greeting.h"

std::string greeting(const std::string& name) {
    return "Hello, " + name + "!";
}
```

```cpp (src/main.cpp)
#include <iostream>

#include "greeting.h"

int main() {
    std::cout << greeting() << '\n';
    return 0;
}
```

## The tests

When you write a new test file, add it to the `add_executable` list.

```cmake (tests/CMakeLists.txt)
include(FetchContent)

# Catch2 is downloaded and built automatically on first configure.
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

# Add new test files to this list as you write them.
add_executable(raytracer_tests
  test_greeting.cpp
)
target_link_libraries(raytracer_tests PRIVATE raytracer_core raytracer_warnings Catch2::Catch2WithMain)

# Registers each TEST_CASE with CTest individually.
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(raytracer_tests)
```

```cpp (tests/test_greeting.cpp)
#include <catch2/catch_test_macros.hpp>

#include "greeting.h"

TEST_CASE("greeting defaults to World", "[greeting]") {
    REQUIRE(greeting() == "Hello, World!");
}

TEST_CASE("greeting uses the given name", "[greeting]") {
    REQUIRE(greeting("Ray") == "Hello, Ray!");
}
```

## Other project files

```text (.gitignore)
build/
.cache/
compile_commands.json
.DS_Store
```

```yaml (.clang-format)
BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 100
```

## For AI assistants

We wrote this `AGENTS.md` before step 6, so it doesn't list the `make` commands. Yours should.

```markdown (AGENTS.md)
# AGENTS.md

## Commands

Run from the repository root.

```sh
cmake --preset unix-debug          # configure (first time only)
cmake --build --preset unix-debug  # build
./build/unix-debug/raytracer       # run
ctest --preset unix-debug          # test (build first: CTest does not compile)
```

On Windows:

```powershell
cmake --preset windows
cmake --build --preset windows-debug
.\build\windows\Debug\raytracer.exe
ctest --preset windows-debug
```

## Architecture decisions

Our architecture decisions are in `docs/adr/`. Read them before changing the build, the tools or the test setup.

- Never go against an accepted ADR. To change a decision, write a new ADR with status Proposed and ask me.
- Never set an ADR to Accepted.
```

```markdown (CLAUDE.md)
@AGENTS.md
```

## An example ADR

Here is one of ours, so you can see the expected length and tone. Yours should give your own reasons, so don't copy it.

```markdown (docs/adr/0003-catch2.md)
# 3. Use Catch2 for unit tests

## Context

The project is developed with test-driven development, so it needs a C++ unit testing framework. We want one whose tests are human readable.

We considered GoogleTest as the alternative.

## Decision

We will write unit tests with Catch2 v3, in `tests/`. CMake downloads Catch2 with `FetchContent` on the first configure, pinned to tag `v3.8.1`, and builds it automatically. The tests link `Catch2::Catch2WithMain`, so they do not need their own `main`.

## Status

Accepted

## Consequences

- Test names are plain sentences and assertions are ordinary C++ expressions, for example `TEST_CASE("greeting uses the given name", "[greeting]")` with `REQUIRE(greeting("Ray") == "Hello, Ray!")`.
- The first configure needs internet access to download Catch2 from GitHub. This also applies in the dev container, because Catch2 is not part of the image.
- Catch2 is built from source as part of the project, which adds to the first build.
- Upgrading Catch2 is a manual change to the pinned tag.
- Tests are written against Catch2's macros, so changing framework later means rewriting them.
```

## Windows without the container

We recommend the dev container on every system. If you work natively on Windows, you need Visual Studio 2022 with the "Desktop development with C++" workload, CMake 3.25 or newer and Git. `make` is not available by default, so use the presets from `CMakePresets.json`:

```powershell
cmake --workflow --preset windows-debug            # configure, build and test
cmake --build --preset windows-debug-run           # build, then run
cmake --build --preset windows-debug-clean         # clean
```
