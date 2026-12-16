#pragma once

#include "destruction/Vector3.h"

namespace destruction
{
    struct Plane
    {
        Vector3 normal;
        double offset = 0.0;

        double signedDistance(const Vector3& point) const;
    };

    Plane createPlane(const Vector3& pointOnPlane, const Vector3& normal);

    bool intersectSegmentWithPlane(const Vector3& start, const Vector3& end, const Plane& plane, Vector3& intersection, double epsilon = 1e-12);
    
    
}