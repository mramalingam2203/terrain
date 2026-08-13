#include <iostream>
#include <iomanip>

#include "core/terrain.hpp"
#include "core/terrain_parameters.hpp"
#include "cpu/cpu_terrain_generator.hpp"

int main()
{
    // --------------------------------------------------
    // Terrain configuration
    // --------------------------------------------------

    TerrainParameters parameters;

    parameters.width         = 10;
    parameters.height        = 10;
    parameters.terrainSize   = 100.0f;

    parameters.frequency     = 0.08f;
    parameters.amplitude     = 20.0f;

    parameters.minHeight    = -20.0f;
    parameters.maxHeight    = 20.0f;

    // --------------------------------------------------
    // Create terrain
    // --------------------------------------------------

    TerrainData terrain;

    // --------------------------------------------------
    // Create CPU generator
    // --------------------------------------------------

    CPUTerrainGenerator generator;

    std::cout
        << "Terrain Generator: "
        << generator.name()
        << "\n";

    // --------------------------------------------------
    // Generate terrain
    // --------------------------------------------------

    generator.generate(
        terrain,
        parameters
    );

    // --------------------------------------------------
    // Print terrain information
    // --------------------------------------------------

    std::cout
        << "Terrain size: "
        << terrain.width
        << " x "
        << terrain.height
        << "\n";

    std::cout
        << "Terrain samples: "
        << terrain.sampleCount()
        << "\n";

    std::cout
        << "Minimum height: "
        << terrain.minHeight()
        << "\n";

    std::cout
        << "Maximum height: "
        << terrain.maxHeight()
        << "\n";

    // --------------------------------------------------
    // Print height field
    // --------------------------------------------------

    std::cout << "\nHeight Field:\n\n";

    std::cout
        << std::fixed
        << std::setprecision(2);

    for (int z = 0; z < terrain.height; ++z)
    {
        for (int x = 0; x < terrain.width; ++x)
        {
            std::cout
                << std::setw(7)
                << terrain.at(x, z)
                << " ";
        }

        std::cout << '\n';
    }

    // --------------------------------------------------
    // Test a few world coordinates
    // --------------------------------------------------

    std::cout << "\nCoordinate Test:\n\n";

    int testX = terrain.width / 2;
    int testZ = terrain.height / 2;

    std::cout
        << "Grid coordinate: ("
        << testX
        << ", "
        << testZ
        << ")\n";

    std::cout
        << "World coordinate: ("
        << terrain.worldX(testX)
        << ", "
        << terrain.worldZ(testZ)
        << ")\n";

    std::cout
        << "Height: "
        << terrain.at(testX, testZ)
        << "\n";

    return 0;
}
