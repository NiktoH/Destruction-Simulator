#include "destruction/Fracture.h"
#include "destruction/MeshCutter.h"
#include "destruction/Plane.h"

#include <stdexcept>
#include <utility>

namespace destruction
{
    namespace{
        Mesh clipMesh(
            const Mesh& mesh,
            const Plane& plane,
            bool keepPositive,
            double epsilon
        )
        {
            if(mesh.vertices.empty())
            {
                return Mesh{};
            }

            MeshSplitResult split = splitMeshByPlane(
                mesh,
                plane,
                epsilon
            );

            if(split.wasSplit)
            {
                if(keepPositive)
                {
                    return std::move(split.positive);
                }
                return std::move(split.negative);
            }

            bool allInside = true;

            for(const Vector3& vertex : mesh.vertices)
            {
                double distance = plane.signedDistance(vertex);

                if(keepPositive && distance < -epsilon)
                {
                    allInside = false;
                    break;
                }

                if(!keepPositive && distance > epsilon)
                {
                    allInside = false;
                    break;
                }
            }

            if(allInside)
            {
                return mesh;
            }

            return Mesh{};
        }
    }
    std::vector<Mesh> fractureMesh(
        const Mesh& mesh,
        const std::vector <Vector3>& seeds,
        double epsilon
    )
    {
        if(seeds.empty())
        {
            throw std::invalid_argument("Al least one seed required");
        }

        for(std::size_t i = 0; i < seeds.size(); i++)
        {
            for(std::size_t j = i + 1; j < seeds.size(); j++)
            {
                Vector3 difference = seeds[i] - seeds[j];

                if(difference.lengthSquared() <= epsilon * epsilon)
                {
                    throw std::invalid_argument("Dublicate seeds!");
                }
            }
        }

        std::vector<Mesh> fragments;

        for(std::size_t i = 0; i < seeds.size(); i++)
        {
            Mesh cell = mesh;

            for(std::size_t j = 0; j < seeds.size(); j++)
            {
                if(i == j)
                {
                    continue;
                }

                Vector3 direction = seeds[j] - seeds[i];
                Vector3 midpoint = (seeds[i] + seeds[j]) * 0.5;

                Plane bisector = createPlane(midpoint, direction);

                cell = clipMesh(cell, bisector, false, epsilon);

                if(cell.vertices.empty() || cell.triangles.empty())
                {
                    break;
                }
            }
            if(!cell.vertices.empty() && !cell.triangles.empty())
            {
                fragments.push_back(std::move(cell));
            }
        }
        return fragments;
    }
}