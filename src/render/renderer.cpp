#include "render/renderer.h"

Image Renderer::render(const Scene& scene, const Camera& camera, unsigned int width, unsigned int height) const {
    return renderTile(scene, camera, Tile{0, 0, width, height});
}

Image Renderer::renderTile(const Scene& scene, const Camera& camera, const Tile& tile) const {
    Image img(tile.width, tile.height);
    for (unsigned int ty = 0; ty < tile.height; ++ty) {
        for (unsigned int tx = 0; tx < tile.width; ++tx) {
            img.setPixel(tx, ty, scene.trace(camera.rayForPixel(tile.x + tx, tile.y + ty)));
        }
    }
    return img;
}
