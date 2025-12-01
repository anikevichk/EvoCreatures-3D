#pragma once
#include "../../worlds/WorldContext.h"
#include "../../CameraController.h"
#include <reactphysics3d/reactphysics3d.h>

class MockWorldContext : public WorldContext {
public:
    rp3d::PhysicsCommon mockPhysicsCommon;
    reactphysics3d::PhysicsWorld* mockPhysicsWorld;

    MockWorldContext() { mockPhysicsWorld = mockPhysicsCommon.createPhysicsWorld();}
    rp3d::PhysicsCommon& physics() override {return mockPhysicsCommon;}
    reactphysics3d::PhysicsWorld*& physicsWorld() override { return mockPhysicsWorld;}

    CameraController& camera() override {
        static CameraController dummyCamera;
        return dummyCamera;
    }
};
