#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include <string>

#include "colour/colour.h"
#include "geometry/mesh.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "io/obj_loader.h"
#include "io/png_saver.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "render/image.h"
#include "render/renderer.h"
#include "render/scene.h"

int main(int argc, char* argv[])
{
    std::string outputPath = "output/render.png";

    if (argc >= 2)
    {
        const std::string arg1 = argv[1];
        if (arg1.size() >= 5 && arg1.substr(arg1.size() - 5) == ".json")
        {
            std::cerr << "Error: JSON scene loading is not yet available (pending issue #6).\n";
            return 1;
        }
        outputPath = arg1;
    }
    if (argc >= 3)
    {
        outputPath = argv[2];
    }

    constexpr unsigned int width = 1200;
    constexpr unsigned int height = 800;

    if (std::filesystem::exists("../CMakeLists.txt"))
    {
        std::filesystem::current_path("..");
    }

    const std::filesystem::path outFile(outputPath);
    if (outFile.has_parent_path()) {
        std::filesystem::create_directories(outFile.parent_path());
    }

    const Light sun(Vector(-1.0, 1.5, -1.0), Colour(1.0, 1.0, 0.95));
    Scene scene(sun, Colour(0.45, 0.65, 0.95), 0.15);
    scene.setMaxReflections(3);

    auto sphereMaterial = std::make_shared<LambertShader>(Colour(0.9, 0.25, 0.2), 0.5);
    auto triangleMaterial = std::make_shared<LambertShader>(Colour(0.2, 0.75, 0.45));
    auto floorMaterial = std::make_shared<LambertShader>(Colour(0.75, 0.75, 0.75), 0.3);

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
    const Renderer renderer;
    const Image img = renderer.render(scene, camera, width, height);

    const PngSaver saver(outputPath);
    saver.save(img);
    std::cout << "Rendered " << outputPath << " (" << width << "x" << height << ")\n";
    return 0;
}
