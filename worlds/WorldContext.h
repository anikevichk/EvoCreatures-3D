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
    virtual reactphysics3d::PhysicsWorld *&physicsWorld() = 0;
    virtual  CameraController& camera() = 0;

    virtual ~WorldContext(){};
};
