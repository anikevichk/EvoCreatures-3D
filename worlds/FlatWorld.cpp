#include "FlatWorld.h"
#include "../constants.h"
#include <raylib.h>
#include "../object/PhysicsObject.h"

void FlatWorld::build(WorldContext& app) {

    app.box().createStaticBox(
        app.physics(),
        app.physicsWorld(),
        rp3d::Vector3(50.0f, 1.0f, 50.0f),
        rp3d::Vector3(0.0f, -1.0f, 0.0f)
    );

    app.box().createBox(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS, 1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f)
    );

    app.sphere().createSphere(
        app.physics(),
        app.physicsWorld(),
        1.0f, 1.0f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f)
    );
}

void FlatWorld::renderBackground(const WorldContext& app) const {
    DrawCube(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, DARKGRAY);
    DrawCubeWires(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, BLACK);

    Vector3 boxPos = app.box().getRenderPosition();
    DrawCube(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);

    Vector3 spherePos = app.sphere().getRenderPosition();
    DrawSphere(spherePos, 1.0f, BLUE);
}
