#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include <raylib.h>
#include "../constants.h"

class PhysicsObject {
public:
    PhysicsObject() = default;

    void createBox(rp3d::PhysicsCommon& physicsCommon,
                   rp3d::PhysicsWorld* world,
                   const rp3d::Vector3& halfExtents,
                   float massKg,
                   const rp3d::Vector3& startPos);

    void applyWaterPhysics(const WaterParams& wp);

    Vector3 getRenderPosition() const;

    rp3d::RigidBody* getBody() { return body; }

    void reset();

private:
    rp3d::RigidBody*    body  = nullptr;
    rp3d::PhysicsWorld* world = nullptr;
    rp3d::Vector3       halfExtents{0, 0, 0};
};
