#include "WaterWorld.h"
#include "../constants.h"
#include "rlgl.h"
#include <raylib.h>

void WaterWorld::build(AppState& app) {
    rp3d::Transform floorTransform(
        rp3d::Vector3(0.0f, -4.0f, 0.0f),
        rp3d::Quaternion::identity()
    );
    rp3d::RigidBody* floorBody = app.world->createRigidBody(floorTransform);
    floorBody->setType(rp3d::BodyType::STATIC);

    rp3d::BoxShape* floorShape =
        app.physicsCommon.createBoxShape(rp3d::Vector3(50.0f, 1.0f, 50.0f));
    floorBody->addCollider(floorShape, rp3d::Transform::identity());

    float cubeMassKg = 0.7f;

    app.box.createBox(app.physicsCommon, app.world,
                      BOX_HALF_EXTENTS, cubeMassKg,
                      rp3d::Vector3(0.0f, 6.0f, 0.0f));
}

void WaterWorld::renderBackground(const AppState&) const {
    DrawCube     (Vector3{ 0.0f, -2.0f, 0.0f }, 100.0f, 2.0f, 100.0f, DARKBLUE);
    DrawCubeWires(Vector3{ 0.0f, -2.0f, 0.0f }, 100.0f, 2.0f, 100.0f, BLACK);
}

void WaterWorld::renderOverlay(const AppState&) const {
    Color waterColor = { 0, 100, 255, 150 };

    rlDisableDepthMask();

    DrawCube(
        Vector3{ 0.0f, WATER_CENTER_Y, 0.0f },
        100.0f, WATER_HEIGHT, 100.0f,
        waterColor
    );

    rlEnableDepthMask();
}

void WaterWorld::updatePhysicsExtras(AppState& app, float dt) {
    WaterParams wp{
        WATER_SURFACE_Y,
        BOX_VOLUME,
        1.0f,
        4.0f,
        9.81f
    };
    app.box.applyWaterPhysics(wp);
}
