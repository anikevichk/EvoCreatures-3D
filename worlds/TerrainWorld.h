#pragma once
#include "BaseWorld.h"

struct TerrainWorld : public BaseWorld {
public:
    const char* getName() const override { return "WORLD 2: TERRAIN"; }

    void build(WorldContext& app) override;
    void renderBackground(const WorldContext& app) const override;

    static float GetTerrainHeight(int gx, int gz);
};
