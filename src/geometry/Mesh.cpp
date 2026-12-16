#include "destruction/Mesh.h"

#include <stdexcept>

namespace destruction
{
    Mesh createCube(double size)
    {
        if (size <= 0.0)
        {
            throw std::invalid_argument(
                "Cube size must be greater than zero"
            );
        }

        Mesh mesh;

        double h = size * 0.5;

        mesh.vertices =
        {
            //Down
            Vector3(-h, -h, -h),
            Vector3( h, -h, -h),
            Vector3( h,  h, -h),
            Vector3(-h,  h, -h),

            //Up
            Vector3(-h, -h,  h),
            Vector3( h, -h,  h),
            Vector3( h,  h,  h),
            Vector3(-h,  h,  h)
        };

        mesh.triangles =
        {
            // Нижняя грань
            {0, 2, 1},
            {0, 3, 2},

            // Верхняя грань
            {4, 5, 6},
            {4, 6, 7},

            // Передняя грань
            {0, 1, 5},
            {0, 5, 4},

            // Правая грань
            {1, 2, 6},
            {1, 6, 5},

            // Задняя грань
            {2, 3, 7},
            {2, 7, 6},

            // Левая грань
            {3, 0, 4},
            {3, 4, 7}
        };

        return mesh;
    }
}