#include "obj_loader.h"

#include <sstream>
#include <string>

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
            std::array<std::string, 3> face{};
            fields >> face[0] >> face[1] >> face[2];
            triangles.push_back({vertices.at(std::stoul(face[0]) - 1),
                                 vertices.at(std::stoul(face[1]) - 1),
                                 vertices.at(std::stoul(face[2]) - 1)});
        }
    }
    return triangles;
}
