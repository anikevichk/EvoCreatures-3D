/*
 *Declaration of Water object inherited from base object, has no hitbox,
 *so it can collide with other entities
 *Matvii Ivashchenko
 */

#pragma once
#include <optional>
#include "BaseObject.h"

class WaterObject : public BaseObject {
public:
    WaterObject(
        rp3d::PhysicsCommon& physics,
        rp3d::PhysicsWorld* world,
        rp3d::Vector3 startPos,
        rp3d::Vector3 halfExtents,
        Color color
    ) : BaseObject(physics, world, startPos),
        halfExtents_(halfExtents),
        color_(color) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams& wp) override{};
    void draw() override;

private:
    std::optional<Vector3> drawPosition_;
    rp3d::Vector3 halfExtents_;
    Color color_;
};
