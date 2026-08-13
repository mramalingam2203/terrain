#pragma once

#include "../core/terrain_generator.hpp"

class CPUTerrainGenerator : public TerrainGenerator
{
public:

    void generate(
        TerrainData& terrain,
        const TerrainParameters& parameters
    ) override;

    const char* name() const override;
};
