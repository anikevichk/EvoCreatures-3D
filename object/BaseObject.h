/*
Abstract class for all objects_
Matvii Ivashchenko
*/

#pragma once
#include "../Constants.h" //we must to import header first because it includes reactphysics3d
#include <raylib.h>       // wich conflicts      with raylib if imported after


class BaseObject {
public:
    BaseObject(rp3d::PhysicsCommon& physics,
           rp3d::PhysicsWorld* world,
           rp3d::Vector3 Pos)
    : physicsCommon_(physics), world_(world), startPos_(Pos), body_(nullptr) {}


    virtual ~BaseObject() {
        if (world_ && body_) {
            world_->destroyRigidBody(body_);
            body_ = nullptr;
        }
        world_ = nullptr;
    }

    virtual void createObject() = 0;
    virtual void applyWaterPhysics(const WaterParams& wp) = 0;
    virtual void draw() = 0;
    Vector3 getRenderPosition() const;
    rp3d::RigidBody* body() const;

    rp3d::RigidBody* rigidBody() const { return body_; }
    void destroyBody(rp3d::PhysicsWorld* pw) {
        if (body_) {
            pw->destroyRigidBody(body_);
            body_ = nullptr;
        }
    }

    //==============FOR TESTING PURPOSES=======
#ifdef UNIT_TEST
    rp3d::RigidBody* getBody() { return body_; }
    rp3d::Vector3 getPosition() const { return startPos_; }
    void setPosition(const rp3d::Vector3& newPosition) {
        startPos_ = newPosition;
        if (body_ != nullptr) {
            rp3d::Quaternion identityRotation;
            body_->setTransform(rp3d::Transform(newPosition, identityRotation));
        }
    }

#endif

protected:
    rp3d::PhysicsCommon& physicsCommon_;
    rp3d::PhysicsWorld* world_;
    rp3d::Vector3 startPos_;
    rp3d::RigidBody* body_;
};