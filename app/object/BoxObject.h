/*
 *Declaration of dynymic box object inharited from static box
 *Matvii Ivashchenko
 */

#pragma once
#include <optional>

#include "StaticBoxObject.h"
#include "../utils/Constants.h"

class BoxObject : public StaticBoxObject {
public:
    BoxObject(rp3d::PhysicsCommon& physicsCommon,
              rp3d::PhysicsWorld* world,
              const  rp3d::Vector3& Extents,
              float mass,
              rp3d::Vector3 startPos,
              int Width, int Height, int Length, Color clr,std::optional<Vector3> drawPosition = std::nullopt)
    : StaticBoxObject(physicsCommon, world, Extents, startPos, Width, Height, Length, clr, drawPosition),
      massKg_(mass) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams &wp) override;

private:
    float massKg_;
};

