/*
 *Declaration constants used in the project
 *Katsyaryna Anikevich
 */

#pragma once
#include <reactphysics3d/reactphysics3d.h>

namespace rp3d = reactphysics3d;

enum class WorldType { FLAT = 0, PLATFORMS = 1, WATER = 2 };

constexpr float BOX_HALF_EXTENT = 0.5f;
constexpr float BOX_SIZE        = BOX_HALF_EXTENT * 2.0f;
constexpr float BOX_VOLUME      = BOX_SIZE * BOX_SIZE * BOX_SIZE;

const rp3d::Vector3 BOX_HALF_EXTENTS(BOX_HALF_EXTENT, BOX_HALF_EXTENT, BOX_HALF_EXTENT);

constexpr int   TERRAIN_SIZE_X    = 50;
constexpr int   TERRAIN_SIZE_Z    = 50;
constexpr float TERRAIN_CELL_SIZE = 2.0f;

constexpr float SPHERE_RADIUS = 0.1f;

constexpr float WATER_CENTER_Y  = 0.5f;
constexpr float WATER_HEIGHT    = 3.0f;
constexpr float WATER_SURFACE_Y = WATER_CENTER_Y + WATER_HEIGHT * 0.5f;

constexpr uint16_t CG_WORLD    = 1 << 0;
constexpr uint16_t CG_CREATURE = 1 << 1;
constexpr std::uint16_t CAT_CREATURE_SPH = 1 << 2;


struct WaterParams {
    float surfaceY;
    float volume;
    float density;
    float dragK;
    float g;
};

