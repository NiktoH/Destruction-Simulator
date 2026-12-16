#include "destruction/MeshCutter.h"

#include "destruction/TriangleClipper.h"
#include "destruction/Geometry.h"

#include <vector>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace destruction
{
    namespace
    {
        std::size_t addVertex(
            Mesh &mesh,
            const Vector3 &point,
            double epsilon)
        {
            for (std::size_t i = 0; i < mesh.vertices.size(); i++)
            {
                Vector3 difference = mesh.vertices[i] - point;

                if (difference.lengthSquared() <= epsilon * epsilon)
                {
                    return i;
                }
            }

            mesh.vertices.push_back(point);

            return mesh.vertices.size() - 1;
        }

        void addTriangle(
            Mesh &mesh,
            std::size_t a,
            std::size_t b,
            std::size_t c)
        {
            if (a == b || b == c || a == c)
            {
                return;
            }

            mesh.triangles.push_back({a, b, c});
        }

        void addPolygon(
            Mesh &mesh,
            const std::vector<Vector3> &polygon,
            double epsilon)
        {
            if (polygon.size() < 3)
            {
                return;
            }

            std::size_t first = addVertex(
                mesh,
                polygon[0],
                epsilon);

            for (std::size_t i = 1; i + 1 < polygon.size(); i++)
            {
                std::size_t second = addVertex(
                    mesh,
                    polygon[i],
                    epsilon);

                std::size_t third = addVertex(
                    mesh,
                    polygon[i + 1],
                    epsilon);

                addTriangle(
                    mesh,
                    first,
                    second,
                    third);
            }
        }

        void addUniquePoint(
            std::vector<Vector3> &points,
            const Vector3 &point,
            double epsilon)
        {
            for (const Vector3 &existing : points)
            {
                Vector3 difference = existing - point;

                if (difference.lengthSquared() <= epsilon * epsilon)
                {
                    return;
                }
            }
            points.push_back(point);
        }

        std::vector<Vector3> sortBoundaryPoints(const std::vector<Vector3> &points, const Vector3 &normal)
        {
            Vector3 center;

            for (const Vector3 &point : points)
            {
                center += point;
            }

            center = center / static_cast<double>(points.size());

            Vector3 helper;

            if (std::abs(normal.x) < 0.9)
            {
                helper = Vector3(1.0, 0.0, 0.0);
            }
            else
            {
                helper = Vector3(0.0, 1.0, 0.0);
            }

            Vector3 u = helper.cross(normal).normalized();
            Vector3 v = normal.cross(u).normalized();
            std::vector<Vector3> sorted = points;

            std::sort(
                sorted.begin(),
                sorted.end(),
                [&](const Vector3 &a, const Vector3 &b)
                {
                    Vector3 directionA = a - center;
                    Vector3 directionB = b - center;

                    double angleA = std::atan2(
                        directionA.dot(v),
                        directionA.dot(u));

                    double angleB = std::atan2(
                        directionB.dot(v),
                        directionB.dot(u));

                    return angleA < angleB;
                });

            return sorted;
        }

        void addCap(
            Mesh &mesh,
            const std::vector<Vector3> &boundary,
            const Vector3 &center,
            bool positiveSide,
            double epsilon)
        {
            std::size_t centerIndex = addVertex(
                mesh,
                center,
                epsilon);

            // Создаём треугольники от центра к контуру
            for (std::size_t i = 0;
                 i < boundary.size();
                 i++)
            {
                const Vector3 &current = boundary[i];

                const Vector3 &next =
                    boundary[(i + 1) % boundary.size()];

                std::size_t currentIndex = addVertex(
                    mesh,
                    current,
                    epsilon);

                std::size_t nextIndex = addVertex(
                    mesh,
                    next,
                    epsilon);

                if (positiveSide)
                {
                    addTriangle(
                        mesh,
                        centerIndex,
                        nextIndex,
                        currentIndex);
                }
                else
                {
                    addTriangle(
                        mesh,
                        centerIndex,
                        currentIndex,
                        nextIndex);
                }
            }
        }
    }
    MeshSplitResult splitMeshByPlane(
        const Mesh &mesh,
        const Plane &plane,
        double epsilon)
    {
        MeshSplitResult result;

        // Проверяем нормаль плоскости
        if (plane.normal.length() <= epsilon)
        {
            throw std::invalid_argument(
                "Plane normal cannot be zero");
        }

        // Проверяем, находится ли геометрия
        // по обе стороны плоскости
        bool hasPositive = false;
        bool hasNegative = false;

        for (const Vector3 &vertex : mesh.vertices)
        {
            double distance = plane.signedDistance(vertex);

            if (distance > epsilon)
            {
                hasPositive = true;
            }

            if (distance < -epsilon)
            {
                hasNegative = true;
            }
        }

        // Если объект не пересекается плоскостью
        if (!hasPositive || !hasNegative)
        {
            return result;
        }

        // Список точек контура разреза
        std::vector<Vector3> boundaryPoints;

        // Обрабатываем все треугольники
        for (const Triangle &triangle : mesh.triangles)
        {
            // Проверяем правильность индексов
            if (triangle.a >= mesh.vertices.size() ||
                triangle.b >= mesh.vertices.size() ||
                triangle.c >= mesh.vertices.size())
            {
                throw std::invalid_argument(
                    "Mesh contains invalid triangle indices");
            }

            // Получаем вершины
            const Vector3 &a = mesh.vertices[triangle.a];
            const Vector3 &b = mesh.vertices[triangle.b];
            const Vector3 &c = mesh.vertices[triangle.c];

            // Разрезаем треугольник
            std::vector<Vector3> positivePolygon =
                clipTriangleByPlane(
                    a, b, c, plane, true, epsilon);

            std::vector<Vector3> negativePolygon =
                clipTriangleByPlane(
                    a, b, c, plane, false, epsilon);

            // Добавляем полигоны в соответствующие Mesh
            addPolygon(
                result.positive,
                positivePolygon,
                epsilon);

            addPolygon(
                result.negative,
                negativePolygon,
                epsilon);

            // Проверяем пересечение рёбер треугольника
            auto collectEdge = [&](const Vector3 &start,
                                   const Vector3 &end)
            {
                double startDistance =
                    plane.signedDistance(start);

                double endDistance =
                    plane.signedDistance(end);

                bool crosses =
                    (startDistance < -epsilon &&
                     endDistance > epsilon) ||
                    (startDistance > epsilon &&
                     endDistance < -epsilon);

                if (crosses)
                {
                    Vector3 intersection;

                    bool found = intersectSegmentWithPlane(
                        start,
                        end,
                        plane,
                        intersection,
                        epsilon);

                    if (found)
                    {
                        addUniquePoint(
                            boundaryPoints,
                            intersection,
                            epsilon);
                    }
                }
            };

            // Проверяем все три ребра
            collectEdge(a, b);
            collectEdge(b, c);
            collectEdge(c, a);
        }

        // Для замкнутого выпуклого объекта
        // ожидаем минимум три точки контура
        if (boundaryPoints.size() < 3)
        {
            return MeshSplitResult{};
        }

        // Нормализуем нормаль
        Vector3 normal = plane.normal.normalized();

        // Упорядочиваем точки контура
        std::vector<Vector3> boundary =
            sortBoundaryPoints(
                boundaryPoints,
                normal);

        // Вычисляем центр контура
        Vector3 center;

        for (const Vector3 &point : boundary)
        {
            center += point;
        }

        center = center / static_cast<double>(boundary.size());

        // Закрываем положительную часть
        addCap(
            result.positive,
            boundary,
            center,
            true,
            epsilon);

        // Закрываем отрицательную часть
        addCap(
            result.negative,
            boundary,
            center,
            false,
            epsilon);

        result.wasSplit = true;

        return result;
    }
}