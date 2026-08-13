#pragma once

#include <vector>
#include <cstddef>
#include <algorithm>

struct TerrainData
{
    // --------------------------------------------------
    // Terrain dimensions
    // --------------------------------------------------

    int width  = 0;
    int height = 0;

    // Physical dimensions of the terrain
    float sizeX = 0.0f;
    float sizeZ = 0.0f;

    // --------------------------------------------------
    // Height field
    //
    // Stored row-major:
    //
    // index = z * width + x
    // --------------------------------------------------

    std::vector<float> heights;

    // --------------------------------------------------
    // Construction
    // --------------------------------------------------

    TerrainData() = default;

    TerrainData(
        int terrainWidth,
        int terrainHeight,
        float terrainSizeX,
        float terrainSizeZ
    )
        : width(terrainWidth),
          height(terrainHeight),
          sizeX(terrainSizeX),
          sizeZ(terrainSizeZ),
          heights(
              static_cast<std::size_t>(terrainWidth) *
              static_cast<std::size_t>(terrainHeight),
              0.0f
          )
    {
    }

    // --------------------------------------------------
    // Resize terrain
    // --------------------------------------------------

    void resize(
        int terrainWidth,
        int terrainHeight,
        float terrainSizeX,
        float terrainSizeZ
    )
    {
        width  = terrainWidth;
        height = terrainHeight;

        sizeX = terrainSizeX;
        sizeZ = terrainSizeZ;

        heights.resize(
            static_cast<std::size_t>(width) *
            static_cast<std::size_t>(height)
        );

        clear();
    }

    // --------------------------------------------------
    // Number of height samples
    // --------------------------------------------------

    std::size_t sampleCount() const
    {
        return heights.size();
    }

    // --------------------------------------------------
    // Access height
    // --------------------------------------------------

    float& at(int x, int z)
    {
        return heights[
            static_cast<std::size_t>(z) *
            static_cast<std::size_t>(width) +
            static_cast<std::size_t>(x)
        ];
    }

    const float& at(int x, int z) const
    {
        return heights[
            static_cast<std::size_t>(z) *
            static_cast<std::size_t>(width) +
            static_cast<std::size_t>(x)
        ];
    }

    // --------------------------------------------------
    // Get world-space X coordinate
    // --------------------------------------------------

    float worldX(int x) const
    {
        if (width <= 1)
            return 0.0f;

        float normalized =
            static_cast<float>(x) /
            static_cast<float>(width - 1);

        return (normalized - 0.5f) * sizeX;
    }

    // --------------------------------------------------
    // Get world-space Z coordinate
    // --------------------------------------------------

    float worldZ(int z) const
    {
        if (height <= 1)
            return 0.0f;

        float normalized =
            static_cast<float>(z) /
            static_cast<float>(height - 1);

        return (normalized - 0.5f) * sizeZ;
    }

    // --------------------------------------------------
    // Clear all height values
    // --------------------------------------------------

    void clear(float value = 0.0f)
    {
        std::fill(
            heights.begin(),
            heights.end(),
            value
        );
    }

    // --------------------------------------------------
    // Find minimum terrain height
    // --------------------------------------------------

    float minHeight() const
    {
        if (heights.empty())
            return 0.0f;

        return *std::min_element(
            heights.begin(),
            heights.end()
        );
    }

    // --------------------------------------------------
    // Find maximum terrain height
    // --------------------------------------------------

    float maxHeight() const
    {
        if (heights.empty())
            return 0.0f;

        return *std::max_element(
            heights.begin(),
            heights.end()
        );
    }
};
