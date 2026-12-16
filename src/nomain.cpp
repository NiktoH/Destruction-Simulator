
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <filesystem>
#include <sstream>
#include <string>

#include "destruction/OBJExporter.h"
#include "destruction/Mesh.h"
#include "destruction/MeshValidation.h"
#include "destruction/SeedGenerator.h"
#include "destruction/Fracture.h"

using namespace destruction;

// Вывод результатов проверки
void printValidation(
    const char* name,
    const Mesh& mesh
)
{
    MeshValidationResult result = validateMesh(mesh);

    std::cout << "\n" << name << '\n';

    std::cout << "Vertices: "
              << mesh.vertices.size() << '\n';

    std::cout << "Triangles: "
              << mesh.triangles.size() << '\n';

    std::cout << "Surface Area: "
              << result.surfaceArea << '\n';

    std::cout << "Signed Volume: "
              << result.signedVolume << '\n';

    std::cout << "Invalid Indices: "
              << result.invalidIndexTriangles << '\n';

    std::cout << "Degenerate Triangles: "
              << result.degenerateTriangles << '\n';

    std::cout << "Boundary Edges: "
              << result.boundaryEdges << '\n';

    std::cout << "Non-Manifold Edges: "
              << result.nonManifoldEdges << '\n';

    std::cout << "Inconsistent Edges: "
              << result.inconsistentOrientationEdges << '\n';

    std::cout << "Unused Vertices: "
              << result.unusedVertices << '\n';

    std::cout << "Closed: "
              << (result.isClosed() ? "Yes" : "No")
              << '\n';

    std::cout << "Valid: "
              << (result.isValid() ? "Yes" : "No")
              << '\n';

    std::cout << "Outward Oriented: "
              << (result.isOutwardOriented() ? "Yes" : "No")
              << '\n';
}

int main()
{
    const double cubeSize = 2.0;

    const std::size_t fragmentCount = 5;

    const unsigned int randomSeed = 42;

    // Создаём куб
    Mesh cube = createCube(cubeSize);

    std::cout << std::fixed << std::setprecision(6);

    std::cout << "Mesh Validation Simulator\n";

    // Проверяем исходный куб
    printValidation("Original Cube", cube);

    // Создаём границы генерации
    double halfSize = cubeSize * 0.5;

    Vector3 minBounds(
        -halfSize,
        -halfSize,
        -halfSize
    );

    Vector3 maxBounds(
        halfSize,
        halfSize,
        halfSize
    );

    // Генерируем точки
    std::vector<Vector3> seeds = generateRandomSeeds(
        fragmentCount,
        minBounds,
        maxBounds,
        randomSeed,
        0.15
    );

    // Создаём осколки
    std::vector<Mesh> fragments = fractureMesh(
        cube,
        seeds
    );


    // Папка для исходного объекта
    std::filesystem::path outputDirectory = "output";

    // Папка для отдельных осколков
    std::filesystem::path fragmentsDirectory =
        outputDirectory / "fragments";

    std::string errorMessage;

    // Экспорт исходного куба
    std::filesystem::path originalPath =
        outputDirectory / "original_cube.obj";

    if (!ExportMeshToObject(
        cube,
        originalPath,
        errorMessage
    ))
    {
        std::cerr << "Export error: "
                  << errorMessage << '\n';

        return 1;
    }

    std::cout << "\nOriginal cube exported!\n";

    // Экспортируем каждый осколок
    for (std::size_t i = 0;
         i < fragments.size();
         i++)
    {
        // Формируем имя файла
        std::ostringstream fileName;

        fileName << "fragment_"
                 << std::setw(3)
                 << std::setfill('0')
                 << i + 1
                 << ".obj";

        // Формируем полный путь
        std::filesystem::path filePath =
            fragmentsDirectory / fileName.str();

        // Экспортируем Mesh
        if (!ExportMeshToObject(
            fragments[i],
            filePath,
            errorMessage
        ))
        {
            std::cerr << "Export error: "
                      << errorMessage << '\n';

            return 1;
        }

        std::cout << "Exported: "
                  << filePath.string() << '\n';
    }

    std::cout << "\nAll fragments exported successfully!\n";


    std::cout << "\nGenerated Fragments: "
              << fragments.size() << '\n';

    double totalVolume = 0.0;

    std::size_t validFragments = 0;

    // Проверяем каждый осколок
    for (std::size_t i = 0; i < fragments.size(); i++)
    {
        printValidation("Fragment", fragments[i]);

        MeshValidationResult result =
            validateMesh(fragments[i]);

        if (result.isValid() && result.isOutwardOriented())
        {
            validFragments++;
        }

        totalVolume += result.signedVolume;
    }

    // Итоговая проверка
    double originalVolume =
        cubeSize * cubeSize * cubeSize;

    double volumeDifference = std::abs(
        originalVolume - totalVolume
    );

    std::cout << "\nFinal Report\n";

    std::cout << "Generated: "
              << fragments.size() << '\n';

    std::cout << "Valid Fragments: "
              << validFragments << '\n';

    std::cout << "Original Volume: "
              << originalVolume << '\n';

    std::cout << "Total Fragments Volume: "
              << totalVolume << '\n';

    std::cout << "Volume Difference: "
              << volumeDifference << '\n';

    return 0;
}
