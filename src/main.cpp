
#include <raylib.h>
#include <rlImGui.h>
#include <imgui.h>

#include "destruction/Mesh.h"

// Преобразование нашего Vector3 в Vector3 raylib
::Vector3 toRaylibVector(
    const destruction::Vector3& vector
)
{
    return
    {
        static_cast<float>(vector.x),
        static_cast<float>(vector.y),
        static_cast<float>(vector.z)
    };
}

// Отрисовка координатной сетки XY
void drawGrid()
{
    const int gridSize = 10;

    Color gridColor =
    {
        65, 73, 88, 255
    };

    for (int i = -gridSize; i <= gridSize; i++)
    {
        float position = static_cast<float>(i);

        // Линии вдоль оси Y
        DrawLine3D(
            { position, -10.0f, 0.0f },
            { position,  10.0f, 0.0f },
            gridColor
        );

        // Линии вдоль оси X
        DrawLine3D(
            { -10.0f, position, 0.0f },
            {  10.0f, position, 0.0f },
            gridColor
        );
    }

    // Оси координат
    DrawLine3D(
        { 0.0f, 0.0f, 0.0f },
        { 3.0f, 0.0f, 0.0f },
        RED
    );

    DrawLine3D(
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 3.0f, 0.0f },
        GREEN
    );

    DrawLine3D(
        { 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 3.0f },
        BLUE
    );
}

// Отрисовка нашего Mesh
void drawMesh(
    const destruction::Mesh& mesh,
    bool showWireframe
)
{
    Color surfaceColor =
    {
        130, 180, 220, 255
    };

    Color wireColor =
    {
        25, 32, 42, 255
    };

    // Перебираем все треугольники
    for (const destruction::Triangle& triangle :
         mesh.triangles)
    {
        // Получаем вершины
        const destruction::Vector3& a =
            mesh.vertices[triangle.a];

        const destruction::Vector3& b =
            mesh.vertices[triangle.b];

        const destruction::Vector3& c =
            mesh.vertices[triangle.c];

        // Преобразуем координаты для raylib
        ::Vector3 pointA = toRaylibVector(a);
        ::Vector3 pointB = toRaylibVector(b);
        ::Vector3 pointC = toRaylibVector(c);

        // Отрисовываем поверхность
        DrawTriangle3D(
            pointA,
            pointB,
            pointC,
            surfaceColor
        );

        // Отрисовываем рёбра
        if (showWireframe)
        {
            DrawLine3D(pointA, pointB, wireColor);
            DrawLine3D(pointB, pointC, wireColor);
            DrawLine3D(pointC, pointA, wireColor);
        }
    }
}

int main()
{
    // Размер окна
    const int screenWidth = 1280;
    const int screenHeight = 800;

    // Настройки окна
    SetConfigFlags(
        FLAG_WINDOW_RESIZABLE |
        FLAG_MSAA_4X_HINT
    );

    InitWindow(
        screenWidth,
        screenHeight,
        "Destruction Simulator"
    );

    SetTargetFPS(60);

    rlImGuiSetup(true);

    // Создаём камеру
    Camera3D camera{};

    camera.position =
    {
        4.0f, -6.0f, 4.0f
    };

    camera.target =
    {
        0.0f, 0.0f, 0.0f
    };

    // Используем Z как вертикальную ось
    camera.up =
    {
        0.0f, 0.0f, 1.0f
    };

    camera.fovy = 45.0f;

    camera.projection = CAMERA_PERSPECTIVE;

    // Создаём наш куб
    destruction::Mesh cube =
        destruction::createCube(2.0);

    // Настройки интерфейса
    bool showGrid = true;
    bool showWireframe = true;
    bool cubeSelected = true;

    bool imguiCapturesMouse = false;

    // Главный цикл приложения
    while (!WindowShouldClose())
    {
        // Управление камерой
        // Не вращаем камеру, если мышь занята интерфейсом
        if (!imguiCapturesMouse)
        {
            UpdateCamera(
                &camera,
                CAMERA_FREE
            );
        }

        // Начинаем отрисовку
        BeginDrawing();

        ClearBackground(
            Color{ 28, 32, 40, 255 }
        );

        // 3D-сцена
        BeginMode3D(camera);

        if (showGrid)
        {
            drawGrid();
        }

        drawMesh(cube, showWireframe);

        EndMode3D();

        // Начинаем отрисовку ImGui
        rlImGuiBegin();

        // ----------------------------
        // Панель Hierarchy
        // ----------------------------

        ImGui::SetNextWindowSize(
            ImVec2(250, 300),
            ImGuiCond_FirstUseEver
        );

        ImGui::Begin("Hierarchy");

        ImGui::Text("Scene Objects");

        ImGui::Separator();

        ImGui::Selectable(
            "Cube",
            &cubeSelected
        );

        ImGui::End();

        // ----------------------------
        // Панель Properties
        // ----------------------------

        ImGui::SetNextWindowSize(
            ImVec2(280, 350),
            ImGuiCond_FirstUseEver
        );

        ImGui::Begin("Properties");

        if (cubeSelected)
        {
            ImGui::Text("Object: Cube");

            ImGui::Separator();

            ImGui::Text("Geometry");

            ImGui::Text(
                "Vertices: %d",
                static_cast<int>(cube.vertices.size())
            );

            ImGui::Text(
                "Triangles: %d",
                static_cast<int>(cube.triangles.size())
            );

            ImGui::Separator();

            ImGui::Checkbox(
                "Show Grid",
                &showGrid
            );

            ImGui::Checkbox(
                "Show Wireframe",
                &showWireframe
            );
        }
        else
        {
            ImGui::Text("No object selected");
        }

        ImGui::End();

        // ----------------------------
        // Информация о приложении
        // ----------------------------

        ImGui::SetNextWindowSize(
            ImVec2(220, 100),
            ImGuiCond_FirstUseEver
        );

        ImGui::Begin("Application");

        ImGui::Text("Destruction Simulator");

        ImGui::Text(
            "FPS: %d",
            GetFPS()
        );

        ImGui::Text("Renderer: raylib");

        ImGui::End();

        // Завершаем отрисовку ImGui
        rlImGuiEnd();

        // Запоминаем, занята ли мышь интерфейсом
        imguiCapturesMouse =
            ImGui::GetIO().WantCaptureMouse;

        EndDrawing();
    }

    rlImGuiShutdown();
    // Закрываем приложение
    CloseWindow();

    return 0;
}
