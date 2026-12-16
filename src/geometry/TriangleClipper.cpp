#include "destruction/TriangleClipper.h"

#include <cmath>

namespace destruction
{
    void appendUnique(std::vector <Vector3>& polygon, const Vector3& point, double epsilon)
    {
        if(!polygon.empty())
        {
            Vector3 difference = polygon.back() - point;
            
            if(difference.lengthSquared() <= epsilon * epsilon)
            {
                return;
            }
        }
        polygon.push_back(point);
    }

    std::vector <Vector3> clipTriangleByPlane(
        const Vector3& a,
        const Vector3& b,
        const Vector3& c,
        const Plane& plane,
        bool keepPositive,
        double epsilon
    )
    {
        std::vector<Vector3> input = {a, b, c};
        std::vector<Vector3> output;

        double da = plane.signedDistance(a);
        double db = plane.signedDistance(b);
        double dc = plane.signedDistance(c);

        bool allOnPlane = std::abs(da) <= epsilon && std::abs(db) <= epsilon && std::abs(dc) <= epsilon;

        if(allOnPlane)
        {
            if(keepPositive)
            {
                return input;
            }
            return output;
        }

        for(std::size_t i = 0; i < input.size(); i++)
        {
            const Vector3& current = input[i];
            const Vector3& next = input[(i + 1) % input.size()];

            double currentDistance = plane.signedDistance(current);
            double nextDistance = plane.signedDistance(next);

            bool currentInside;
            bool nextInside;

            if(keepPositive)
            {
                currentInside = currentDistance >= -epsilon;
            }
            else
            {
                currentInside = currentDistance <= epsilon;
                nextInside = nextDistance <= epsilon;
            }

            if(currentInside && nextInside)
            {
                appendUnique(output, next, epsilon);
            }
            else if(currentInside && !nextInside)
            {
                Vector3 intersection;

                if(intersectSegmentWithPlane(current, next, plane, intersection, epsilon))
                {
                    appendUnique(output, intersection, epsilon);
                }
            }

            else if(!currentInside && nextInside)
            {
                Vector3 intersection;

                if(intersectSegmentWithPlane(current, next, plane, intersection, epsilon))
                {
                    appendUnique(output, intersection, epsilon);
                }

                appendUnique(output, next, epsilon);
            }
        }

        if (output.size() > 1)
        {
            Vector3 difference =
                output.front() - output.back();

            if (difference.lengthSquared() <= epsilon * epsilon)
            {
                output.pop_back();
            }
        }

        return output;
    }
}