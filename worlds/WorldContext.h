//
// Created by mivashch on 11/23/25.
//
#pragma once
#include <reactphysics3d/reactphysics3d.h>



class PhysicsWorld;
class PhysicsCommon;
class PhysicsObject;
class CameraController;

class  WorldContext {
    public:
    virtual rp3d::PhysicsCommon& physics() = 0;
    virtual rp3d::PhysicsWorld* physicsWorld() = 0;

    virtual const PhysicsObject& box() const = 0;   // not sure that this is best decision ever
    virtual const PhysicsObject& sphere() const = 0;
    virtual PhysicsObject& box() = 0;
    virtual PhysicsObject& sphere() = 0;

    virtual  CameraController& camera() = 0;

    WorldContext() = default;
    virtual ~WorldContext(){};
};
