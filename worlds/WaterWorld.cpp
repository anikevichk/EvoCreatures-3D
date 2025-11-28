#include "WaterWorld.h"
#include "../constants.h"
#include <raylib.h>
#include "../object/StaticBoxObject.h"
#include "../object/BoxObject.h"
#include "../object/SphereObject.h"




void WaterWorld::build(WorldContext& app) {
    objectManager->create<StaticBoxObject>(
        app.physics(),
        app.physicsWorld(),
        rp3d::Vector3(50.0f, 1.0f, 50.0f),
        rp3d::Vector3(0.0f, -4.0f, 0.0f));

    float cubeMassKg = 0.7f;
    objectManager->create<BoxObject>(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS, cubeMassKg,
        rp3d::Vector3(0.0f, 5.0f, 0.0f));

    objectManager->create<SphereObject>(
        app.physics(),
        app.physicsWorld(),
        1.0f, 0.7f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f));
}

void WaterWorld::renderBackground(const WorldContext&) const {
    DrawCube(Vector3{ 0.0f, -2.0f, 0.0f }, 100.0f, 2.0f, 100.0f, DARKBLUE);
    DrawCubeWires(Vector3{ 0.0f, -2.0f, 0.0f }, 100.0f, 2.0f, 100.0f, BLACK);
}

void WaterWorld::renderOverlay(const WorldContext& app) const {
    Color waterColor = { 0, 100, 255, 150 };

    BeginBlendMode(BLEND_ALPHA);

    DrawCube(
        {0, WATER_CENTER_Y, 0},
        100, WATER_HEIGHT, 100,
        waterColor
    );

    EndBlendMode();


    Vector3 boxPos = objectManager->objects[1]->getRenderPosition();
    DrawCube(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);

    float sphereRadius = 1.0f;
    Vector3 spherePos = objectManager->objects[2]->getRenderPosition();
    DrawSphere(spherePos, sphereRadius, RED);
}

void WaterWorld::updatePhysicsExtras(WorldContext& app, float dt) {

    WaterParams wp{
        WATER_SURFACE_Y,
        BOX_VOLUME,
        1.0f,
        4.0f,
        9.81f
    };

    objectManager->objects[1]->applyWaterPhysics(wp);
    objectManager->objects[2]->applyWaterPhysics(wp);
}
