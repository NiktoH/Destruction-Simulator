#include "destruction/OBJExporter.h"

#include <fstream>
#include <iomanip>
#include <limits>
#include <system_error>
#include <string>

namespace destruction
{
    bool ExportMeshToObject(
        Mesh& mesh,
        std::filesystem::path& filePath,
        std::string& errorMessage
    )
    {
        errorMessage.clear();

        if(mesh.vertices.empty())
        {
            errorMessage = "Mesh has no vertices";
            return false;
        }

         if(mesh.triangles.empty())
        {
            errorMessage = "Mesh has no triangles";
            return false;
        }

        for(std::size_t i = 0; i < mesh.triangles.size(); i++)
        {
            const Triangle& triangle = mesh.triangles[i];

            if(triangle.a >= mesh.vertices.size() || triangle.b >= mesh.vertices.size() || triangle.c >= mesh.vertices.size())
            {
                errorMessage = "Invalid vertex index in triangle" + std::to_string(i);

                return false;
            }
        }

        std::filesystem::path parent = filePath.parent_path();

        if(!parent.empty())
        {
            std::error_code filesystemError;

            std::filesystem::create_directories(parent, filesystemError);

            if(filesystemError)
            {
                errorMessage = "Cannot create directories" + filesystemError.message();

                return false;
            }
        }

        std::ofstream file(filePath);

        if(!file.is_open())
        {
            errorMessage = "Cannot open file" + filePath.string();

            return false;
        }

        file << "# Exported by Destruction Simulator\n";
        file << "o " << filePath.stem().string() << "\n\n";

        file << std::setprecision(std::numeric_limits<double>::max_digits10);

        for(const Vector3& vertex : mesh.vertices)
        {
            file << "v " << vertex.x << " " << vertex.y << " " << vertex.z << "\n";
        }

        file << "\n";

        for(const Triangle& triangle : mesh.triangles)
        {
            file << "f " << triangle.a + 1 << " " << triangle.b + 1 << " " << triangle.c + 1 << "\n";
        }

        file.close();

        if(!file)
        {
            errorMessage = "Error while writing OBJ data";

            return false;
        }

        return true;
    }
}