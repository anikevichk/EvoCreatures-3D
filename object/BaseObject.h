#ifndef OBJECT_H
#define OBJECT_H

#include <reactphysics3d/reactphysics3d.h>
#include "raylib.h"
#include "../constants.h"

class BaseObject {
public:
    BaseObject(rp3d::PhysicsCommon& physicsCommon,
               rp3d::PhysicsWorld* world,
               const rp3d::Vector3& startPos)
        : body(nullptr), world(world), physicsCommon(physicsCommon), startPos(startPos) {
    }

    Vector3 getRenderPosition() const;

    virtual void createObject() = 0;
    virtual void applyWaterPhysics(const WaterParams &wp) = 0;

protected:
    rp3d::RigidBody* body;
    rp3d::PhysicsWorld* world;
    rp3d::PhysicsCommon& physicsCommon;
    rp3d::Vector3 startPos;
};

#endif // OBJECT_H
