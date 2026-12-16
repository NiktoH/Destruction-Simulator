#pragma once

#include <vector>
#include <cstddef>

#include "destruction/Vector3.h"

namespace destruction
{
    std::vector<Vector3> generateRandomSeeds(
        std::size_t count,
        const Vector3& minbounds,
        const Vector3& maxbounds,
        unsigned int randomSeed = 42,
        double minDistance = 0.05
    );
}