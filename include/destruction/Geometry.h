#pragma once

#include "destruction/Vector3.h"

namespace destruction
{
    double distanceBetweenPoints(
        const Vector3& pointA,
        const Vector3& pointB
    );

    Vector3 triangleNormal(
    const Vector3& pointA,
    const Vector3& pointB,
    const Vector3& pointC
    );

    double triangleArea(
        const Vector3& pointA,
        const Vector3& pointB,
        const Vector3& pointC
    );
}