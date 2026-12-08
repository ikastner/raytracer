#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "colour/colour.h"
#include "geometry/mesh.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "io/obj_loader.h"
#include "io/png_saver.h"
#include "io/scene_loader.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "math/vector.h"
#include "render/camera.h"
#include "render/image.h"
#include "render/renderer.h"
#include "render/scene.h"

namespace {
struct CommandLineOptions {
    std::optional<std::filesystem::path> scenePath;
    std::string outputPath = "output/render.png";
};

CommandLineOptions parseCommandLine(int argc, char* argv[]) {
    CommandLineOptions options;
    if (argc >= 2) {
        const std::filesystem::path inputPath(argv[1]);
        if (inputPath.extension() == ".json") {
            options.scenePath = std::filesystem::absolute(inputPath);
        } else {
            options.outputPath = inputPath.string();
        }
    }
    if (argc >= 3) {
        options.outputPath = argv[2];
    }
    return options;
}

LoadedScene makeDefaultScene() {
    constexpr unsigned int width = 1200;
    constexpr unsigned int height = 800;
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

    return {std::move(scene), Camera(Vector(0.0, 0.5, -3.5), width, height), width, height};
}

void renderAndSave(const LoadedScene& loaded, const std::string& outputPath) {
    const std::filesystem::path outFile(outputPath);
    if (outFile.has_parent_path()) {
        std::filesystem::create_directories(outFile.parent_path());
    }

    const Renderer renderer;
    const Image image = renderer.render(loaded.scene, loaded.camera, loaded.width, loaded.height);
    const PngSaver saver(outputPath);
    saver.save(image);
    std::cout << "Rendered " << outputPath << " (" << loaded.width << "x" << loaded.height << ")\n";
}
}

int main(int argc, char* argv[]) {
    try {
        const CommandLineOptions options = parseCommandLine(argc, argv);
        if (std::filesystem::exists("../CMakeLists.txt")) {
            std::filesystem::current_path("..");
        }

        const LoadedScene loaded = options.scenePath.has_value()
            ? SceneLoader::load(*options.scenePath)
            : makeDefaultScene();
        renderAndSave(loaded, options.outputPath);
    } catch (const std::runtime_error& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
