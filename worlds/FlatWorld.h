#pragma once
#include "../AppState.h"

struct FlatWorld : public IWorld {
    const char* getName() const override { return "WORLD 1: FLOOR"; }

    void build(AppState& app) override;
    void renderBackground(const AppState& app) const override;
};
