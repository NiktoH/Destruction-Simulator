#pragma once

#include "destruction/Mesh.h"
#include "destruction/Plane.h"

namespace destruction
{
    struct MeshSplitResult
    {
        Mesh positive;
        Mesh negative;
        bool wasSplit = false;
    };

    MeshSplitResult splitMeshByPlane(
        const Mesh& mesh,
        const Plane& plane,
        double epsilon = 1e-9
    );
}