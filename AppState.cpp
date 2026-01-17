/*
 *Implemenattion of main app class
 *Katsyaryna Anikevich
 */
#include "AppState.h"
#include "./worlds/BaseWorld.h"
#include "evolution/EvolutionManager.h"


static void DestroyPhysicsWorld(AppState& app) {
    if (app.world_) {
        app.physicsCommon_.destroyPhysicsWorld(app.world_);
        app.world_ = nullptr;
    }
}

void AppState::buildCurrentWorld() {
    rp3d::PhysicsWorld::WorldSettings settings;
    settings.gravity = rp3d::Vector3(0.0f, -9.81f, 0.0f);
    world_ = physicsCommon_.createPhysicsWorld(settings);
}

AppState* AppState::instance = nullptr;

AppState *AppState::getInstance() {
    if (instance == nullptr) {
        instance = new AppState();
    }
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
    evolution_ = EvolutionManager();
    cameraController_.init({ 0.0f, 5.0f, 10.0f }, 60.0f);
    SetMousePosition(GetScreenWidth() / 2, GetScreenHeight() / 2);

    buildCurrentWorld();
    worldManager_.current().build(*this);
}


void AppState::shutdown() {
    DestroyPhysicsWorld(*this);
    CloseWindow();
}

void AppState::updateWorldSelection() {
    if (IsKeyPressed(KEY_RIGHT)) {
        worldManager_.next(*this);
        buildCurrentWorld();
        worldManager_.current().build(*this);
    }

    if (IsKeyPressed(KEY_LEFT)) {
        worldManager_.prev(*this);
        buildCurrentWorld();
        worldManager_.current().build(*this);
    }
}

void AppState::updatePhysics( float timeStep) {
    if (!world_) return;
    if (timeStep <= 0.0f) return;

    world_->update(timeStep); //!!!!!!

    worldManager_.current().updatePhysicsExtras(*this, timeStep);
}

void AppState::renderScene() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(cameraController_.camera_);

    BaseWorld* currentWorld = &worldManager_.current();


    if (currentWorld) {
        currentWorld->renderBackground(*this);
    }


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