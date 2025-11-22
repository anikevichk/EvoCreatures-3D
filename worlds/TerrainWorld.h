#pragma once
#include "../AppState.h"

struct TerrainWorld : public IWorld {
    const char* getName() const override { return "WORLD 2: TERRAIN"; }

    void build(AppState& app) override;
    void renderBackground(const AppState& app) const override;
};
