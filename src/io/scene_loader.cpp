#include "scene_loader.h"

#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include <nlohmann/json.hpp>

#include "geometry/plane.h"
#include "geometry/shape.h"
#include "geometry/sphere.h"
#include "material/lambert_shader.h"

namespace {
using Json = nlohmann::json;

Vector readVector(const Json& values) {
    return Vector(
        values.at("x").get<double>(),
        values.at("y").get<double>(),
        values.at("z").get<double>());
}

Colour readColour(const Json& values) {
    return Colour(
        values.at("r").get<double>(),
        values.at("g").get<double>(),
        values.at("b").get<double>());
}

std::shared_ptr<const Material> readMaterial(const Json& object) {
    const Json& material = object.at("material");
    return std::make_shared<LambertShader>(
        readColour(material.at("colour")),
        material.at("reflectivity").get<double>());
}

std::unique_ptr<Shape> readShape(const Json& object) {
    const auto material = readMaterial(object);
    const std::string type = object.at("type").get<std::string>();

    if (type == "sphere") {
        return std::make_unique<Sphere>(
            readVector(object.at("position")),
            object.at("radius").get<double>(),
            material);
    }
    if (type == "plane") {
        return std::make_unique<Plane>(
            readVector(object.at("position")),
            readVector(object.at("normal")),
            material);
    }
    throw std::runtime_error("Unsupported scene object type: " + type);
}

Json readSceneFile(const std::filesystem::path& scenePath) {
    std::ifstream sceneFile(scenePath);
    if (!sceneFile.is_open()) {
        throw std::runtime_error("Unable to open scene file: " + scenePath.string());
    }
    try {
        return Json::parse(sceneFile);
    } catch (const Json::exception& error) {
        throw std::runtime_error(
            "Invalid JSON in scene file '" + scenePath.string() + "': " + error.what());
    }
}

Camera readCamera(const Json& root, unsigned int width, unsigned int height) {
    const Json& camera = root.at("camera");
    return Camera::fromScreen({
        readVector(camera.at("eye")),
        readVector(camera.at("screenCentre")),
        camera.at("screenWidth").get<double>(),
        width,
        height
    });
}

Scene readScene(const Json& root) {
    const Json& sun = root.at("sun");
    const Light light(readVector(sun.at("direction")) * -1.0, Colour(1.0, 1.0, 1.0));
    Scene scene(light, readColour(root.at("background")), root.at("ambient").get<double>());
    scene.setMaxReflections(root.at("reflections").get<unsigned int>());
    for (const Json& object : root.at("objects")) {
        scene.addShape(readShape(object));
    }
    return scene;
}

LoadedScene buildLoadedScene(const Json& root) {
    const Json& image = root.at("image");
    const unsigned int width = image.at("width").get<unsigned int>();
    const unsigned int height = image.at("height").get<unsigned int>();
    Scene scene = readScene(root);
    Camera camera = readCamera(root, width, height);
    return {std::move(scene), std::move(camera), width, height};
}
}

LoadedScene SceneLoader::load(const std::filesystem::path& scenePath) {
    const Json root = readSceneFile(scenePath);
    try {
        return buildLoadedScene(root);
    } catch (const Json::exception& error) {
        throw std::runtime_error(
            "Invalid scene description in '" + scenePath.string() + "': " + error.what());
    }
}
