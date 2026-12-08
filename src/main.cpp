#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>

#include "colour/colour.h"
#include "geometry/mesh.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "io/jpeg_saver.h"
#include "io/obj_loader.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "render/image.h"
#include "render/scene.h"

int main() {
    constexpr unsigned int width = 1200;
    constexpr unsigned int height = 800;

    if (std::filesystem::exists("../CMakeLists.txt")) {
        std::filesystem::current_path("..");
    }
    std::filesystem::create_directories("output");

    const Light sun(Vector(-1.0, 1.5, -1.0), Colour(1.0, 1.0, 0.95));
    Scene scene(sun, Colour(0.45, 0.65, 0.95), 0.15);

    auto sphereMaterial = std::make_shared<LambertShader>(Colour(0.9, 0.25, 0.2));
    auto triangleMaterial = std::make_shared<LambertShader>(Colour(0.2, 0.75, 0.45));
    auto floorMaterial = std::make_shared<LambertShader>(Colour(0.75, 0.75, 0.75));

    scene.addShape(std::make_unique<Sphere>(Vector(-0.9, 0.0, 1.2), 1.0, sphereMaterial));
    std::ifstream model("triangle.obj");
    const ObjLoader loader;
    std::vector<Triangle> triangles;
    for (const auto& vertices : loader.load(model)) {
        triangles.emplace_back(vertices[0], vertices[1], vertices[2], triangleMaterial);
    }
    scene.addShape(std::make_unique<Mesh>(triangles));
    scene.addShape(std::make_unique<Plane>(Vector(0.0, -1.0, 0.0), Vector(0.0, 1.0, 0.0), floorMaterial));

    const Camera camera(Vector(0.0, 0.5, -3.5), width, height);
    Image img(width, height);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            img.setPixel(x, y, scene.trace(camera.rayForPixel(x, y)));
        }
    }

    const JpegSaver saver("output/m2_scene.jpg");
    saver.save(img);
    std::cout << "Rendered output/m2_scene.jpg (" << width << "x" << height << ")\n";
    return 0;
}
