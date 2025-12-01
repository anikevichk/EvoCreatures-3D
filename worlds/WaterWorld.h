/*
 *Declaration of world_ with water inherited from base world_
 *Katsyaryna Anikevich
 */

#pragma once
#include "BaseWorld.h"

struct WaterWorld : public BaseWorld {
public:
    const char* getName() const override { return "WORLD 3: WATER"; }

    void build(WorldContext& app) override;
    void renderBackground(const WorldContext& app) const override;
    void updatePhysicsExtras(WorldContext& app, float dt) override;
};
