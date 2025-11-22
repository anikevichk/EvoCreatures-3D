#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include <raylib.h>
#include <memory>
#include <vector>

#include "constants.h"
#include "object/PhysicsObject.h"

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
    Camera3D            camera{};
    rp3d::PhysicsCommon physicsCommon;
    rp3d::PhysicsWorld* world = nullptr;

    PhysicsObject box;

    std::vector<std::unique_ptr<IWorld>> worlds;
    int currentWorldIndex = 0;

    float cameraYaw = 0.0f;
    float cameraPitch = 0.0f;

    bool mouseNavigationEnabled = false;

    bool isMousePressed = false;
};

void InitApp(AppState& app);
void Shutdown(AppState& app);

void UpdateWorldSelection(AppState& app);
void UpdatePhysics(AppState& app, float timeStep);
void UpdateCameraMovement(AppState& app, float timeStep);
void RenderScene(const AppState& app);
void UpdateCameraRotation(AppState& app);


template <typename T>
T Clamp(T value, T min, T max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
