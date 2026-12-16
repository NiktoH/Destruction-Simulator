
#include "destruction/MeshValidation.h"

#include "destruction/Geometry.h"

#include <map>
#include <utility>
#include <algorithm>
#include <vector>

namespace destruction
{
    namespace
    {
        // Информация об использовании ребра
        struct EdgeInfo
        {
            std::size_t count = 0;

            int directionBalance = 0;
        };

        // Регистрация ребра
        void registerEdge(
            std::map<std::pair<std::size_t, std::size_t>, EdgeInfo>& edges,
            std::size_t start,
            std::size_t end
        )
        {
            // Приводим ребро к единому виду
            std::size_t first = std::min(start, end);
            std::size_t second = std::max(start, end);

            auto& info = edges[{first, second}];

            info.count++;

            // Запоминаем направление
            if (start < end)
            {
                info.directionBalance++;
            }
            else if (start > end)
            {
                info.directionBalance--;
            }
        }
    }

    // Проверка геометрической сетки
    MeshValidationResult validateMesh(
        const Mesh& mesh,
        double epsilon
    )
    {
        MeshValidationResult result;

        // Храним информацию обо всех рёбрах
        std::map<
            std::pair<std::size_t, std::size_t>,
            EdgeInfo
        > edges;

        // Отмечаем используемые вершины
        std::vector<bool> usedVertices(
            mesh.vertices.size(),
            false
        );

        // Обрабатываем все треугольники
        for (const Triangle& triangle : mesh.triangles)
        {
            // Проверяем индексы
            if (triangle.a >= mesh.vertices.size() ||
                triangle.b >= mesh.vertices.size() ||
                triangle.c >= mesh.vertices.size())
            {
                result.invalidIndexTriangles++;
                continue;
            }

            // Помечаем вершины как используемые
            usedVertices[triangle.a] = true;
            usedVertices[triangle.b] = true;
            usedVertices[triangle.c] = true;

            // Регистрируем три ребра
            registerEdge(
                edges,
                triangle.a,
                triangle.b
            );

            registerEdge(
                edges,
                triangle.b,
                triangle.c
            );

            registerEdge(
                edges,
                triangle.c,
                triangle.a
            );

            // Получаем координаты
            const Vector3& a = mesh.vertices[triangle.a];
            const Vector3& b = mesh.vertices[triangle.b];
            const Vector3& c = mesh.vertices[triangle.c];

            // Вычисляем векторы рёбер
            Vector3 edgeAB = b - a;
            Vector3 edgeAC = c - a;

            // Векторное произведение
            Vector3 crossProduct = edgeAB.cross(edgeAC);

            double twiceArea = crossProduct.length();

            // Проверяем площадь
            if (twiceArea <= epsilon)
            {
                result.degenerateTriangles++;
                continue;
            }

            // Добавляем площадь
            result.surfaceArea += twiceArea * 0.5;

            // Вычисляем подписанный объём
            result.signedVolume +=
                a.dot(b.cross(c)) / 6.0;
        }

        // Анализируем все рёбра
        for (const auto& entry : edges)
        {
            const EdgeInfo& info = entry.second;

            if (info.count == 1)
            {
                // Ребро принадлежит только одному треугольнику
                result.boundaryEdges++;
            }
            else if (info.count > 2)
            {
                // Ребро используется более двух раз
                result.nonManifoldEdges++;
            }
            else if (info.count == 2 &&
                     info.directionBalance != 0)
            {
                // Два треугольника используют ребро
                // в одинаковом направлении
                result.inconsistentOrientationEdges++;
            }
        }

        // Подсчитываем неиспользуемые вершины
        for (bool used : usedVertices)
        {
            if (!used)
            {
                result.unusedVertices++;
            }
        }

        return result;
    }
}
