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

// Функция инициализации
void InitApp(AppState& app) {
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "E3D");
    SetTargetFPS(60);

    app.camera.position = { 15.0f, 10.0f, 15.0f };
    app.camera.target = { 0.0f, 0.0f, 0.0f };
    app.camera.up = { 0.0f, 1.0f, 0.0f };
    app.camera.fovy = 45.0f;
    app.camera.projection = CAMERA_PERSPECTIVE;

    app.cameraPitch = 30.0f;
    app.cameraYaw = 30.0f;

    SetMousePosition(GetScreenWidth() / 2, GetScreenHeight() / 2);

    app.worlds.emplace_back(std::make_unique<FlatWorld>());
    app.worlds.emplace_back(std::make_unique<TerrainWorld>());
    app.worlds.emplace_back(std::make_unique<WaterWorld>());

    app.currentWorldIndex = 0;
    BuildCurrentWorld(app);
}


void UpdateCameraRotation(AppState& app) {
    float sensitivity = 0.1f;

    Vector2 mouseDelta = GetMouseDelta();

    app.cameraYaw += mouseDelta.x * sensitivity;
    app.cameraPitch += mouseDelta.y * sensitivity;

    app.cameraPitch = Clamp(app.cameraPitch, -89.0f, 89.0f);

    app.camera.target.x = app.camera.position.x + cosf(DEG2RAD * app.cameraYaw) * cosf(DEG2RAD * app.cameraPitch);
    app.camera.target.y = app.camera.position.y - sinf(DEG2RAD * app.cameraPitch);  // Камера смотрит вниз при увеличении
    app.camera.target.z = app.camera.position.z + sinf(DEG2RAD * app.cameraYaw) * cosf(DEG2RAD * app.cameraPitch);
}

void UpdateCameraMovement(AppState& app, float deltaTime) {
    float moveSpeed = 10.0f;

    if (IsKeyDown(KEY_W)) {
        app.camera.position.x += (app.camera.target.x - app.camera.position.x) * moveSpeed * deltaTime;
        app.camera.position.y += (app.camera.target.y - app.camera.position.y) * moveSpeed * deltaTime;
        app.camera.position.z += (app.camera.target.z - app.camera.position.z) * moveSpeed * deltaTime;
    }
    if (IsKeyDown(KEY_S)) {
        app.camera.position.x -= (app.camera.target.x - app.camera.position.x) * moveSpeed * deltaTime;
        app.camera.position.y -= (app.camera.target.y - app.camera.position.y) * moveSpeed * deltaTime;
        app.camera.position.z -= (app.camera.target.z - app.camera.position.z) * moveSpeed * deltaTime;
    }

    if (IsKeyDown(KEY_A)) {
        float crossX = (app.camera.target.y - app.camera.position.y) * app.camera.up.z - (app.camera.target.z - app.camera.position.z) * app.camera.up.y;
        float crossY = (app.camera.target.z - app.camera.position.z) * app.camera.up.x - (app.camera.target.x - app.camera.position.x) * app.camera.up.z;
        float crossZ = (app.camera.target.x - app.camera.position.x) * app.camera.up.y - (app.camera.target.y - app.camera.position.y) * app.camera.up.x;

        app.camera.position.x -= crossX * moveSpeed * deltaTime;
        app.camera.position.y -= crossY * moveSpeed * deltaTime;
        app.camera.position.z -= crossZ * moveSpeed * deltaTime;
    }
    if (IsKeyDown(KEY_D)) {
        float crossX = (app.camera.target.y - app.camera.position.y) * app.camera.up.z - (app.camera.target.z - app.camera.position.z) * app.camera.up.y;
        float crossY = (app.camera.target.z - app.camera.position.z) * app.camera.up.x - (app.camera.target.x - app.camera.position.x) * app.camera.up.z;
        float crossZ = (app.camera.target.x - app.camera.position.x) * app.camera.up.y - (app.camera.target.y - app.camera.position.y) * app.camera.up.x;

        app.camera.position.x += crossX * moveSpeed * deltaTime;
        app.camera.position.y += crossY * moveSpeed * deltaTime;
        app.camera.position.z += crossZ * moveSpeed * deltaTime;
    }
}

void Shutdown(AppState& app) {
    DestroyPhysicsWorld(app);
    CloseWindow();
}

void UpdateWorldSelection(AppState& app) {
    int worldCount = static_cast<int>(app.worlds.size());
    if (worldCount == 0) return;

    if (IsKeyPressed(KEY_RIGHT)) {
        app.currentWorldIndex = (app.currentWorldIndex + 1) % worldCount;
        BuildCurrentWorld(app);
    }
    if (IsKeyPressed(KEY_LEFT)) {
        app.currentWorldIndex = (app.currentWorldIndex - 1 + worldCount) % worldCount;
        BuildCurrentWorld(app);
    }
}

void UpdatePhysics(AppState& app, float timeStep) {
    if (!app.world) return;

    app.world->update(timeStep);

    if (!app.worlds.empty() &&
        app.currentWorldIndex >= 0 &&
        app.currentWorldIndex < static_cast<int>(app.worlds.size())) {
        app.worlds[app.currentWorldIndex]->updatePhysicsExtras(app, timeStep);
    }
}

void RenderScene(const AppState& app) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode3D(app.camera);

    const IWorld* world = nullptr;
    if (!app.worlds.empty() &&
        app.currentWorldIndex >= 0 &&
        app.currentWorldIndex < static_cast<int>(app.worlds.size())) {
        world = app.worlds[app.currentWorldIndex].get();
    }

    if (world) {
        world->renderBackground(app);
    }

    Vector3 boxPos = app.box.getRenderPosition();
    DrawCube     (boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);

    if (world) {
        world->renderOverlay(app);
    }

    EndMode3D();

    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    DrawText("<", 40, screenH - 80, 50, DARKGRAY);
    DrawText(">", screenW - 70, screenH - 80, 50, DARKGRAY);

    if (world) {
        const char* name = world->getName();
        int textWidth = MeasureText(name, 20);
        DrawText(name, screenW/2 - textWidth/2, screenH - 60, 20, BLACK);
    }

    DrawText("LEFT/RIGHT: change world", 10, 10, 18, DARKGRAY);
    DrawFPS(10, 30);

    EndDrawing();
}

