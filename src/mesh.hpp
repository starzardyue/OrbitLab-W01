#pragma once
#include <array>
#include <cstdint>
#include <istream>
#include <vector>
struct Vertex { float x, y, z; };
using Face = std::array<std::uint32_t, 3>;
struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<Face> faces;
};
// Teaching subset only. Errors throw std::runtime_error; never return partial geometry.
Mesh readObj(std::istream& source);
