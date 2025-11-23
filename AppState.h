#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include <raylib.h>

#include "constants.h"
#include "object/PhysicsObject.h"
#include "CameraController.h"

namespace rp3d = reactphysics3d;

struct AppState;

struct IWorld {
    virtual ~IWorld() = default;

    virtual const char* getName() const = 0;
    virtual void build(AppState& app) = 0;
    virtual void renderBackground(const AppState& app) const = 0;
    virtual void renderOverlay(const AppState& app) const { }
    virtual void updatePhysicsExtras(AppState& app, float dt) { }
};

struct AppState {
    rp3d::PhysicsCommon physicsCommon;
    rp3d::PhysicsWorld* world = nullptr;

    PhysicsObject box;
    PhysicsObject sphere;

    std::vector<std::unique_ptr<IWorld>> worlds;
    int currentWorldIndex = 0;

    CameraController cameraController;

    void init();
    void shutdown();
    void updateWorldSelection();
    void updatePhysics(float dt);
    void renderScene();
};


