#pragma once

#include <cstdint>

struct TerrainParameters
{
    // --------------------------------------------------
    // Terrain resolution
    // --------------------------------------------------

    int width  = 256;
    int height = 256;

    // Physical size of the terrain
    float terrainSize = 100.0f;

    // --------------------------------------------------
    // Procedural noise parameters
    // --------------------------------------------------

    // Random seed.
    // The same seed should produce reproducible terrain.
    std::uint32_t seed = 42;

    // Base frequency of the noise
    float frequency = 0.02f;

    // Overall height/amplitude
    float amplitude = 20.0f;

    // Number of noise octaves
    int octaves = 6;

    // Frequency multiplier between octaves
    float lacunarity = 2.0f;

    // Amplitude multiplier between octaves
    float persistence = 0.5f;

    // --------------------------------------------------
    // Height shaping
    // --------------------------------------------------

    // Controls how aggressively heights are shaped.
    float heightExponent = 1.0f;

    // Minimum terrain height
    float minHeight = -10.0f;

    // Maximum terrain height
    float maxHeight = 20.0f;

    // --------------------------------------------------
    // Utility
    // --------------------------------------------------

    float vertexSpacing() const
    {
        if (width <= 1)
            return terrainSize;

        return terrainSize /
               static_cast<float>(width - 1);
    }

    std::size_t sampleCount() const
    {
        return static_cast<std::size_t>(width) *
               static_cast<std::size_t>(height);
    }
};
