#pragma once

#include <filesystem>

#include "render/camera.h"
#include "render/scene.h"

struct LoadedScene {
    Scene scene;
    Camera camera;
    unsigned int width = 0;
    unsigned int height = 0;
};

class SceneLoader {
public:
    [[nodiscard]] static LoadedScene load(const std::filesystem::path& scenePath);
};
