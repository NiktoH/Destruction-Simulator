#pragma once 

#include <filesystem>
#include <string>

#include "destruction/Mesh.h"

namespace destruction
{
    bool ExportMeshToObject(
        Mesh& mesh,
        std::filesystem::path& filePath,
        std::string& errorMessage
    );
}