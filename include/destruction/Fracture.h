#pragma once

#include <vector>

#include "destruction/Mesh.h"
#include "destruction/Vector3.h"

namespace destruction
{
   std::vector<Mesh> fractureMesh(
        const Mesh& mesh,
        const std::vector<Vector3>& seeds,
        double epsilon = 1e-9
   );
}