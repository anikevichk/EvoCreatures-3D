/*
 *Declaration of simple flat world_, inherited from base world_
 *Katsyaryna Anikevich
 */

#pragma once
#include "BaseWorld.h"

class  FlatWorld : public BaseWorld {
public:
    const char* getName() const override { return "WORLD 1: FLOOR"; }
    void build(WorldContext& app) override;
    void renderBackground(const WorldContext& app) const override;
};
