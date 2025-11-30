#pragma once
#include "../constants.h"
#include <raylib.h>


class BaseObject {
public:
    BaseObject( rp3d::PhysicsCommon& physics,
        rp3d::PhysicsWorld* world,
        rp3d::Vector3 Pos) : physicsCommon(physics), world(world), startPos(Pos){};

    virtual ~BaseObject() {
        body = nullptr;
        world = nullptr;
    }
    virtual void createObject() = 0;
    virtual void applyWaterPhysics(const WaterParams& wp) = 0;
    virtual void draw() = 0;
    Vector3 getRenderPosition() const;

    //==============FOR TESTING PURPOSES=======
#ifdef UNIT_TEST
    rp3d::RigidBody* getBody() { return body; }
    rp3d::Vector3 getPosition() const { return startPos; }
    void BaseObject::setPosition(const rp3d::Vector3& newPosition) {
        startPos = newPosition;
        if (body != nullptr) {
            rp3d::Quaternion identityRotation;
            body->setTransform(rp3d::Transform(newPosition, identityRotation));
        }
    }

#endif

protected:
    rp3d::PhysicsCommon& physicsCommon;
    rp3d::PhysicsWorld* world;
    rp3d::Vector3 startPos;
    rp3d::RigidBody* body;
};