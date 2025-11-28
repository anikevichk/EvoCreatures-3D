#include <reactphysics3d/reactphysics3d.h>
#include <raylib.h>
#include "../constants.h"
#pragma once


class PhysicsObject {
public:
    PhysicsObject() : body(nullptr), world(nullptr), halfExtents(0.0f, 0.0f, 0.0f) {}

    void createBox(rp3d::PhysicsCommon& physicsCommon,
                   rp3d::PhysicsWorld* world,
                   const rp3d::Vector3& halfExtents,
                   float massKg,
                   const rp3d::Vector3& startPos);

    void createStaticBox(rp3d::PhysicsCommon& physicsCommon,
                         rp3d::PhysicsWorld* world,
                         const rp3d::Vector3& halfExtents,
                         const rp3d::Vector3& startPos);

    void createSphere(rp3d::PhysicsCommon& physicsCommon,
                      rp3d::PhysicsWorld* world,
                      float radius,
                      float massKg,
                      const rp3d::Vector3& startPos);

    void applyWaterPhysics(const WaterParams& wp);

    Vector3 getRenderPosition() const;

    void reset();
    bool isCube() const;

private:
    rp3d::RigidBody* body;
    rp3d::PhysicsWorld* world;
    rp3d::Vector3 halfExtents;
};

