#pragma once

#include "terrain.hpp"
#include "terrain_parameters.hpp"

class TerrainGenerator
{
public:

    virtual ~TerrainGenerator() = default;

    // --------------------------------------------------
    // Generate terrain
    // --------------------------------------------------
    //
    // The implementation is responsible for filling
    // TerrainData using the supplied parameters.
    //
    // --------------------------------------------------

    virtual void generate(
        TerrainData& terrain,
        const TerrainParameters& parameters
    ) = 0;

    // --------------------------------------------------
    // Name of the implementation
    // --------------------------------------------------

    virtual const char* name() const = 0;
};
