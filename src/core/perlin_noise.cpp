#include "perlin_noise.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>
#include <stdexcept>


// ============================================================
// Constructor
// ============================================================

PerlinNoise::PerlinNoise(
    std::uint32_t seed)
{
    // --------------------------------------------------------
    // Create the initial sequence:
    //
    // 0, 1, 2, ... 255
    // --------------------------------------------------------

    std::array<int, 256> values{};

    std::iota(
        values.begin(),
        values.end(),
        0
    );


    // --------------------------------------------------------
    // Seeded random generator
    //
    // Same seed -> same permutation -> same terrain
    // --------------------------------------------------------

    std::mt19937 generator(seed);


    // --------------------------------------------------------
    // Shuffle the permutation table
    // --------------------------------------------------------

    std::shuffle(
        values.begin(),
        values.end(),
        generator
    );


    // --------------------------------------------------------
    // Duplicate the table
    //
    // permutation[0..255]
    // permutation[256..511]
    //
    // This eliminates the need for wrapping with % 256
    // during the noise calculation.
    // --------------------------------------------------------

    for (int i = 0; i < 256; ++i)
    {
        permutation[i] =
            values[i];

        permutation[i + 256] =
            values[i];
    }
}


// ============================================================
// Fade function
// ============================================================
//
// Ken Perlin's improved smoothstep:
//
//     6t^5 - 15t^4 + 10t^3
//
// This ensures smooth interpolation at the lattice points.
// ============================================================

float PerlinNoise::fade(
    float t)
{
    return t * t * t *
           (t * (t * 6.0f - 15.0f)
            + 10.0f);
}


// ============================================================
// Linear interpolation
// ============================================================

float PerlinNoise::lerp(
    float a,
    float b,
    float t)
{
    return a +
           t * (b - a);
}


// ============================================================
// Gradient function
// ============================================================
//
// Selects one of several gradient directions based on
// the hashed lattice coordinate.
// ============================================================

float PerlinNoise::gradient(
    int hash,
    float x,
    float y)
{
    // --------------------------------------------------------
    // Use the low four bits of the hash.
    // --------------------------------------------------------

    int h =
        hash & 15;


    // --------------------------------------------------------
    // Select gradient components.
    // --------------------------------------------------------

    float u =
        h < 8
            ? x
            : y;

    float v =
        h < 4
            ? y
            : (h == 12 || h == 14
                ? x
                : 0.0f);


    // --------------------------------------------------------
    // Apply gradient direction.
    // --------------------------------------------------------

    float first =
        (h & 1)
            ? -u
            : u;

    float second =
        (h & 2)
            ? -2.0f * v
            : 2.0f * v;


    return first + second;
}


// ============================================================
// 2D Perlin noise
// ============================================================

float PerlinNoise::noise(
    float x,
    float y) const
{
    // --------------------------------------------------------
    // Determine lattice cell.
    //
    // floor() identifies the integer grid coordinate.
    // --------------------------------------------------------

    int x0 =
        static_cast<int>(
            std::floor(x)
        );

    int y0 =
        static_cast<int>(
            std::floor(y)
        );


    // --------------------------------------------------------
    // Fractional position inside the cell.
    // --------------------------------------------------------

    float localX =
        x - std::floor(x);

    float localY =
        y - std::floor(y);


    // --------------------------------------------------------
    // Wrap lattice coordinates into [0,255].
    // --------------------------------------------------------

    int ix =
        x0 & 255;

    int iy =
        y0 & 255;


    // --------------------------------------------------------
    // Calculate interpolation weights.
    // --------------------------------------------------------

    float u =
        fade(localX);

    float v =
        fade(localY);


    // --------------------------------------------------------
    // Hash the four corners.
    //
    //        (x0,y0) ---- (x0+1,y0)
    //           |              |
    //           |              |
    //        (x0,y0+1) -- (x0+1,y0+1)
    //
    // --------------------------------------------------------

    int aa =
        permutation[
            permutation[ix] + iy
        ];

    int ab =
        permutation[
            permutation[ix] + iy + 1
        ];

    int ba =
        permutation[
            permutation[ix + 1] + iy
        ];

    int bb =
        permutation[
            permutation[ix + 1] + iy + 1
        ];


    // --------------------------------------------------------
    // Calculate gradient contribution at each corner.
    // --------------------------------------------------------

    float gradientAA =
        gradient(
            aa,
            localX,
            localY
        );

    float gradientBA =
        gradient(
            ba,
            localX - 1.0f,
            localY
        );

    float gradientAB =
        gradient(
            ab,
            localX,
            localY - 1.0f
        );

    float gradientBB =
        gradient(
            bb,
            localX - 1.0f,
            localY - 1.0f
        );


    // --------------------------------------------------------
    // Interpolate along X.
    // --------------------------------------------------------

    float x1 =
        lerp(
            gradientAA,
            gradientBA,
            u
        );

    float x2 =
        lerp(
            gradientAB,
            gradientBB,
            u
        );


    // --------------------------------------------------------
    // Interpolate along Y.
    // --------------------------------------------------------

    return lerp(
        x1,
        x2,
        v
    );
}


// ============================================================
// Normalized noise
// ============================================================

float PerlinNoise::normalizedNoise(
    float x,
    float y) const
{
    float value =
        noise(x, y);

    // Map approximately:
    //
    // [-1, +1]
    //
    // to:
    //
    // [0, 1]

    return value * 0.5f + 0.5f;
}
