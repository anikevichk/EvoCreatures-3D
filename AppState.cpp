#include "AppState.h"

#include "worlds/FlatWorld.h"
#include "worlds/TerrainWorld.h"
#include "worlds/WaterWorld.h"
#include "rlgl.h"

static void DestroyPhysicsWorld(AppState& app) {
    if (app.world) {
        app.physicsCommon.destroyPhysicsWorld(app.world);
        app.world = nullptr;
    }
    app.box.reset();
}

static void BuildCurrentWorld(AppState& app) {
    rp3d::PhysicsWorld::WorldSettings settings;
    settings.gravity = rp3d::Vector3(0.0f, -9.81f, 0.0f);
    app.world = app.physicsCommon.createPhysicsWorld(settings);

    if (!app.worlds.empty() &&
        app.currentWorldIndex >= 0 &&
        app.currentWorldIndex < static_cast<int>(app.worlds.size())) {

        app.worlds[app.currentWorldIndex]->build(app);
        }
}

void AppState::init(){
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "E3D");
    SetTargetFPS(60);

    cameraController.init({ 0.0f, 5.0f, 10.0f }, 60.0f);
    SetMousePosition(GetScreenWidth() / 2, GetScreenHeight() / 2);

    worlds.emplace_back(std::make_unique<FlatWorld>());
    worlds.emplace_back(std::make_unique<TerrainWorld>());
    worlds.emplace_back(std::make_unique<WaterWorld>());

    currentWorldIndex = 0;
    BuildCurrentWorld(*this);
}

void AppState::shutdown() {
    DestroyPhysicsWorld(*this);
    CloseWindow();
}

void AppState::updateWorldSelection() {
    int worldCount = static_cast<int>(worlds.size());
    if (worldCount == 0) return;

    if (IsKeyPressed(KEY_RIGHT)) {
        currentWorldIndex = (currentWorldIndex + 1) % worldCount;
        DestroyPhysicsWorld(*this);
        BuildCurrentWorld(*this);
    }
    if (IsKeyPressed(KEY_LEFT)) {
        currentWorldIndex = (currentWorldIndex - 1 + worldCount) % worldCount;
        DestroyPhysicsWorld(*this);
        BuildCurrentWorld(*this);
    }
}

void AppState::updatePhysics( float timeStep) {
    if (!world) return;
    if (timeStep <= 0.0f) return;

    world->update(timeStep);

    if (!worlds.empty() &&
        currentWorldIndex >= 0 &&
        currentWorldIndex < static_cast<int>(worlds.size())) {
        worlds[currentWorldIndex]->updatePhysicsExtras(*this, timeStep);
    }
}

void AppState::renderScene() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(cameraController.camera);

    IWorld* currentWorld = nullptr;
    if (!worlds.empty() &&
        currentWorldIndex >= 0 &&
        currentWorldIndex < static_cast<int>(worlds.size())) {
        currentWorld = worlds[currentWorldIndex].get();
        }

    if (currentWorld) {
        currentWorld->renderBackground(*this);
    }

    if (currentWorld) {
        currentWorld->renderOverlay(*this);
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

    DrawText("LEFT/RIGHT: change world", 10, 10, 18, DARKGRAY);
    DrawFPS(10, 30);

    EndDrawing();
}