
#pragma once

#include <cstddef>

#include "destruction/Mesh.h"

namespace destruction
{
    // Результат проверки геометрии
    struct MeshValidationResult
    {
        std::size_t invalidIndexTriangles = 0;
        std::size_t degenerateTriangles = 0;

        std::size_t boundaryEdges = 0;
        std::size_t nonManifoldEdges = 0;
        std::size_t inconsistentOrientationEdges = 0;

        std::size_t unusedVertices = 0;

        double surfaceArea = 0.0;
        double signedVolume = 0.0;

        // Проверка замкнутости
        bool isClosed() const
        {
            return boundaryEdges == 0 &&
                   nonManifoldEdges == 0;
        }

        // Общая проверка геометрии
        bool isValid() const
        {
            return invalidIndexTriangles == 0 &&
                   degenerateTriangles == 0 &&
                   boundaryEdges == 0 &&
                   nonManifoldEdges == 0 &&
                   inconsistentOrientationEdges == 0 &&
                   unusedVertices == 0;
        }

        // Проверка наружной ориентации
        bool isOutwardOriented() const
        {
            return isValid() && signedVolume > 0.0;
        }
    };

    // Проверка геометрической сетки
    MeshValidationResult validateMesh(
        const Mesh& mesh,
        double epsilon = 1e-12
    );
}
