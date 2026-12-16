#include "destruction/Plane.h"

#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace destruction
{
    double Plane::signedDistance(const Vector3& point) const
    {
        return normal.dot(point) + offset;
    }

    Plane createPlane(
        const Vector3& pointOnPlane,
        const Vector3& normal
    )
    {
        double magnitude = normal.length();

        if(magnitude <= 1e-12)
        {
            throw std::invalid_argument("Plane normal cannot be zero");
        }
        Vector3 unitNormal = normal / magnitude;

        Plane plane;

        plane.normal = unitNormal;

        plane.offset = -unitNormal.dot(pointOnPlane);

        return plane;
    }

    bool intersectSegmentWithPlane(
        const Vector3& start,
        const Vector3& end,
        const Plane& plane,
        Vector3& intersection,
        double epsilon
    )
    {
        double startDistance = plane.signedDistance(start);
        double endDistance = plane.signedDistance(end);
        double denominator = startDistance - endDistance;

        if(std::abs(denominator) <= epsilon)
        {
            return false;
        }

        double t = startDistance / denominator;

        if(t < -epsilon || t > 1.0 + epsilon)
        {
            return false;
        }

        t = std::clamp(t, 0.0, 1.0);
        intersection = start + (end - start) * t;
        
        return true;
    }
   
}