#pragma once

#include <vector>

#include "destruction/Vector3.h"
#include "destruction/Plane.h"

namespace destruction
{
    std::vector <Vector3> clipTriangleByPlane(
        const Vector3& a,
        const Vector3& b,
        const Vector3& c,
        const Plane& plane,
        bool keepPositive,
        double epsilon = 1e-12
    );
}