#include "destruction/SeedGenerator.h"

#include <random>
#include <stdexcept>

namespace destruction
{
    std::vector<Vector3> generateRandomSeeds(
        std::size_t count,
        const Vector3& minbounds,
        const Vector3& maxbounds,
        unsigned int randomSeed,
        double minDistance
    )
    {
        if(count == 0)
        {
            throw std::invalid_argument("Seed must be greater than zero");
        }

        if(minDistance < 0.0)
        {
            throw std::invalid_argument("Minimal distance can't be negative");
        }

        if(minbounds.x > maxbounds.x || minbounds.y > maxbounds.y || minbounds.z > maxbounds.z)
        {
            throw std::invalid_argument("Invalid generation bounds");
        }

        std::mt19937 generator(randomSeed);

        std::uniform_real_distribution<double> distributionX(minbounds.x, maxbounds.x);
        std::uniform_real_distribution<double> distributionY(minbounds.y, maxbounds.y);
        std::uniform_real_distribution<double> distributionZ(minbounds.z, maxbounds.z);

        std::vector <Vector3> seeds;

        double minDistanceSquared = minDistance * minDistance;

        const std::size_t maxAttempts = 1000;

        for (std::size_t i = 0; i < count; i++)
        {
            bool accepted = false;

            for(std::size_t attempt = 0; attempt < maxAttempts; attempt++)
            {
                Vector3 candidate(distributionX(generator), distributionY(generator), distributionZ(generator));

                bool tooClose = false;

                for(const Vector3& existing : seeds)
                {
                    Vector3 difference = candidate - existing;

                    if(difference.lengthSquared() <= minDistanceSquared)
                    {
                        tooClose = true;
                        break;
                    }
                }

                if(!tooClose)
                {
                    seeds.push_back(candidate);
                    accepted = true;
                    break;
                }
            }
            if(!accepted)
            {
                throw std::runtime_error("Failed to generate enough seeds");
            }
        }
        return seeds;
    }
}