#include "cpu_terrain_generator.hpp"

#include <cmath>
#include <algorithm>

void CPUTerrainGenerator::generate(
    TerrainData& terrain,
    const TerrainParameters& parameters
)
{
    const int width  = parameters.width;
    const int height = parameters.height;

    // --------------------------------------------------
    // Make sure TerrainData has the correct dimensions
    // --------------------------------------------------

    terrain.resize(
        width,
        height,
        parameters.terrainSize,
        parameters.terrainSize
    );

    // --------------------------------------------------
    // Generate height field
    //
    // Initial reference terrain:
    //
    //     h(x,z) = A * sin(f*x) * cos(f*z)
    //
    // This is intentionally simple.
    // We will replace it with procedural noise later.
    // --------------------------------------------------

    for (int z = 0; z < height; ++z)
    {
        for (int x = 0; x < width; ++x)
        {
            float worldX = terrain.worldX(x);
            float worldZ = terrain.worldZ(z);

            float heightValue =
                std::sin(
                    worldX * parameters.frequency
                ) *
                std::cos(
                    worldZ * parameters.frequency
                );

            heightValue *= parameters.amplitude;

            // --------------------------------------------------
            // Height shaping
            // --------------------------------------------------

            if (parameters.heightExponent != 1.0f)
            {
                float sign =
                    heightValue < 0.0f
                        ? -1.0f
                        : 1.0f;

                float magnitude =
                    std::abs(heightValue);

                magnitude =
                    std::pow(
                        magnitude,
                        parameters.heightExponent
                    );

                heightValue =
                    sign * magnitude;
            }

            // --------------------------------------------------
            // Clamp terrain height
            // --------------------------------------------------

            heightValue =
                std::clamp(
                    heightValue,
                    parameters.minHeight,
                    parameters.maxHeight
                );

            terrain.at(x, z) = heightValue;
        }
    }
}

const char* CPUTerrainGenerator::name() const
{
    return "CPU";
}
