#pragma once
#include "../AppState.h"

struct WaterWorld : public IWorld {
    const char* getName() const override { return "WORLD 3: WATER"; }

    void build(AppState& app) override;
    void renderBackground(const AppState& app) const override;
    void renderOverlay(const AppState& app) const override;
    void updatePhysicsExtras(AppState& app, float dt) override;
};
