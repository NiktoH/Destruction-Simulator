#pragma once

#include <vector>
#include <cstddef>

#include "destruction/Vector3.h"

namespace destruction
{
    struct Triangle
    {
        std::size_t a;
        std::size_t b;
        std::size_t c;
    };

    struct Mesh
    {
        std::vector<Vector3> vertices;
        std::vector<Triangle> triangles;
    };

    Mesh createCube(double size);
}