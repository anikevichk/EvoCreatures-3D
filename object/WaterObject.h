//
// Created by mivashch on 11/30/25.
//

#pragma once
#include "BaseObject.h"
#include <optional>

class WaterObject : public BaseObject {
public:
    WaterObject(
        rp3d::PhysicsCommon& physics,
        rp3d::PhysicsWorld* world,
        rp3d::Vector3 startPos,
        rp3d::Vector3 halfExtents,
        Color color
    ) : BaseObject(physics, world, startPos),
        halfExtents(halfExtents),
        color(color) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams& wp) override{};
    void draw() override;

    float surfaceY() const;

private:
    std::optional<Vector3> drawPosition_;
    rp3d::Vector3 halfExtents;
    Color color;
};
