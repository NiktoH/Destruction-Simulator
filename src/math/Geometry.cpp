#include "destruction/Geometry.h"

namespace destruction
{
    double distanceBetweenPoints(
        const Vector3& pointA,
        const Vector3& pointB
    )

    {
        Vector3 difference = pointB - pointA;
        return difference.length();
    }

    Vector3 triangleNormal(
        const Vector3& pointA,
        const Vector3& pointB,
        const Vector3& pointC
    )

    {
        Vector3 edgeAB = pointB - pointA;
        Vector3 edgeAC = pointC - pointA;

        Vector3 normal = edgeAB.cross(edgeAC);
        double magnitude = normal.length();

        if(magnitude < 1e-12)
        {
            return Vector3();
        }

        return normal / magnitude;
    }

    double triangleArea(
        const Vector3& pointA,
        const Vector3& pointB,
        const Vector3& pointC
    )

    {
        Vector3 edgeAB = pointB - pointA;
        Vector3 edgeAC = pointC - pointA;

        Vector3 crossProduct = edgeAB.cross(edgeAC);
        
        return crossProduct.length() * 0.5;
    }
}