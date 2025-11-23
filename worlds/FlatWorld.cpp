#include "FlatWorld.h"
#include "../constants.h"
#include <raylib.h>

void FlatWorld::build(AppState& app) {
    app.box.createStaticBox(app.physicsCommon, app.world,
                            rp3d::Vector3(50.0f, 1.0f, 50.0f),
                            rp3d::Vector3(0.0f, -1.0f, 0.0f));

    app.box.createBox(app.physicsCommon, app.world,
                      BOX_HALF_EXTENTS, 1.0f,
                      rp3d::Vector3(0.0f, 5.0f, 0.0f));

    app.sphere.createSphere(app.physicsCommon, app.world,
                      1.0f, 1.0f,
                      rp3d::Vector3(3.0f, 5.0f, 0.0f));


}

void FlatWorld::renderBackground(const AppState& app) const {
    DrawCube(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, DARKGRAY);
    DrawCubeWires(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, BLACK);

    Vector3 boxPos = app.box.getRenderPosition();
    DrawCube(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);

    float sphereRadius = 1.0f;
    Vector3 spherePos = app.sphere.getRenderPosition();
    DrawSphere(spherePos, sphereRadius, BLUE);
}

