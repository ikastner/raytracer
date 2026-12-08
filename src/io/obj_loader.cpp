#include "obj_loader.h"

#include <sstream>
#include <stdexcept>
#include <string>

namespace {
std::vector<std::array<Vector, 3>> readFace(std::istream& fields,
                                         const std::vector<Vector>& vertices) {
    std::vector<std::string> face;
    for (std::string reference; fields >> reference;) {
        face.push_back(reference);
    }
    if (face.size() != 3 && face.size() != 4) {
        throw std::invalid_argument("OBJ faces must have three or four vertices");
    }
    std::vector<std::array<Vector, 3>> triangles{
        {vertices.at(std::stoul(face[0]) - 1),
         vertices.at(std::stoul(face[1]) - 1),
         vertices.at(std::stoul(face[2]) - 1)}};
    if (face.size() == 4) {
        triangles.push_back({vertices.at(std::stoul(face[0]) - 1),
                             vertices.at(std::stoul(face[2]) - 1),
                             vertices.at(std::stoul(face[3]) - 1)});
    }
    return triangles;
}
}

std::vector<std::array<Vector, 3>> ObjLoader::load(std::istream& input) const {
    std::vector<Vector> vertices;
    std::vector<std::array<Vector, 3>> triangles;
    std::string line;
    while (std::getline(input, line)) {
        std::istringstream fields(line);
        std::string type;
        fields >> type;
        if (type == "v") {
            double x = 0.0, y = 0.0, z = 0.0;
            fields >> x >> y >> z;
            vertices.emplace_back(x, y, z);
        } else if (type == "f") {
            const auto faceTriangles = readFace(fields, vertices);
            triangles.insert(triangles.end(), faceTriangles.begin(), faceTriangles.end());
        }
    }
    return triangles;
}
