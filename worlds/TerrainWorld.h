/*
 *Declaration of terrain world_, inherited from base world_
 *Katsyaryna Anikevich
 */

#pragma once
#include "BaseWorld.h"

struct TerrainWorld : public BaseWorld {
public:
    const char* getName() const override { return "WORLD 2: TERRAIN"; }

    void build(Context& app) override;
    void renderBackground(const Context& app) const override;

    static float GetTerrainHeight(int gx, int gz);
};
