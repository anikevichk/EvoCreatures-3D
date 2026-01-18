/*
 *Declaration of simple flat world_, inherited from base world_
 *Katsyaryna Anikevich
 */

#pragma once
#include "BaseWorld.h"

class  FlatWorld : public BaseWorld {
public:
    const char* getName() const override { return "WORLD 1: FLOOR"; }
    void build(Context& app) override;
    void renderBackground(const Context& app) const override;
    virtual void updatePhysicsExtras(Context& ctx, float dt);

};
