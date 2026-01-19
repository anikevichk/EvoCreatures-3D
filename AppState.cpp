/*
 * Implemenattion of main app class
 * Katsyaryna Anikevich
 */
#include "AppState.h"
#include "./worlds/BaseWorld.h"
#include "ai/evolution/GeneticEvolution.hpp"

AppState::AppState() : Context() {}
AppState::~AppState() = default;


static void CleanupCurrentWorld(AppState& app) {
    rp3d::PhysicsWorld* pw = app.physicsWorld();
    BaseWorld& w = app.worldManager_.current();

    if (pw) {
        for (rp3d::Joint* j : w.joints_) {
            if (j) pw->destroyJoint(j);
        }
    }
    w.joints_.clear();
    w.muscles_.clear();
    w.jointDebug_.clear();


    if (pw && w.objectManager_) {
        w.objectManager_->clearObjects(pw);
    }
}

static void DestroyPhysicsWorld(AppState& app) {
    if (app.world_) {
        app.physicsCommon_.destroyPhysicsWorld(app.world_);
        app.world_ = nullptr;
    }
}

void AppState::buildCurrentWorld() {
    rp3d::PhysicsWorld::WorldSettings settings;
    settings.gravity = rp3d::Vector3(0.0f, -9.81f, 0.0f);

    settings.defaultVelocitySolverNbIterations = 30;
    settings.defaultPositionSolverNbIterations = 15;
    settings.isSleepingEnabled = false;
    world_ = physicsCommon_.createPhysicsWorld(settings);

}

AppState* AppState::instance = nullptr;

AppState* AppState::getInstance() {
    if (instance == nullptr) instance = new AppState();
    return instance;
}

void AppState::destroyInstance() {
    delete instance;
    instance = nullptr;
}

void AppState::init() {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "E3D");
    SetTargetFPS(60);
    cameraController_.init({0.0f, 5.0f, 10.0f}, 60.0f);
    SetMousePosition(GetScreenWidth() / 2, GetScreenHeight() / 2);

    buildCurrentWorld();
    worldManager_.current().build(*this);

    Context& ctx = *this;
    ga_ = std::make_unique<GeneticEvolution>(worldManager_.current(), ctx);
    ga_->start();
}

void AppState::shutdown() {
    ga_.reset();
    CleanupCurrentWorld(*this);
    DestroyPhysicsWorld(*this);
    CloseWindow();
}

void AppState::updateWorldSelection() {

    auto switchWorld = [&](auto moveFn) {
        ga_.reset();
        CleanupCurrentWorld(*this);
        DestroyPhysicsWorld(*this);

        moveFn();
        buildCurrentWorld();
        worldManager_.current().build(*this);

        Context& ctx = *this;
        ga_ = std::make_unique<GeneticEvolution>(worldManager_.current(), ctx);
        ga_->start();
    };

    if (IsKeyPressed(KEY_RIGHT)) switchWorld([&]{ worldManager_.next(*this); });
    if (IsKeyPressed(KEY_LEFT))  switchWorld([&]{ worldManager_.prev(*this); });
}

void AppState::updatePhysics(float timeStep) {
    if (!world_) return;
    if (timeStep <= 0.0f) return;

    if (ga_) ga_->control(timeStep);


    worldManager_.current().updateMuscles(timeStep);

    world_->update(timeStep);


    worldManager_.current().stabilizePhysics();

    worldManager_.current().updatePhysicsExtras(*this, timeStep);
    if (ga_) ga_->step(timeStep);
}

void AppState::renderScene() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(cameraController_.camera_);

    BaseWorld* currentWorld = &worldManager_.current();
    if (currentWorld) currentWorld->renderBackground(*this);

    EndMode3D();

    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    DrawText("<", 40, screenH - 80, 50, DARKGRAY);
    DrawText(">", screenW - 70, screenH - 80, 50, DARKGRAY);

    if (currentWorld) {
        const char* name = currentWorld->getName();
        int textWidth = MeasureText(name, 20);
        DrawText(name, screenW / 2 - textWidth / 2, screenH - 60, 20, BLACK);
    }

    DrawText("LEFT/RIGHT: change world_", 10, 10, 18, DARKGRAY);
    DrawFPS(10, 30);

    EndDrawing();
}