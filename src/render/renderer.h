#pragma once

#include "render/camera.h"
#include "render/image.h"
#include "render/scene.h"

struct Tile {
    unsigned int x = 0;
    unsigned int y = 0;
    unsigned int width = 0;
    unsigned int height = 0;
};

class Renderer {
public:
    [[nodiscard]] Image render(const Scene& scene, const Camera& camera, unsigned int width, unsigned int height) const;
    [[nodiscard]] Image renderTile(const Scene& scene, const Camera& camera, const Tile& tile) const;
};
