#pragma once
#include "../constants.h"
#include <raylib.h>


class BaseObject {
public:
    BaseObject( rp3d::PhysicsCommon& physics,
        rp3d::PhysicsWorld* world,
        rp3d::Vector3 Pos) : physicsCommon(physics), world(world), startPos(Pos){};

    virtual void createObject() = 0;
    virtual void applyWaterPhysics(const WaterParams& wp) = 0;
    Vector3 getRenderPosition() const;
    virtual ~BaseObject() {
        body = nullptr;
        world = nullptr;
    }
protected:
    rp3d::PhysicsCommon& physicsCommon;
    rp3d::PhysicsWorld* world;
    rp3d::Vector3 startPos;
    rp3d::RigidBody* body;
};