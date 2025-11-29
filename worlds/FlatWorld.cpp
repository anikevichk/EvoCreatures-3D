#include "FlatWorld.h"
#include "../constants.h"
#include <raylib.h>
#include "../object/StaticBoxObject.h"
#include "../object/BoxObject.h"
#include "../object/SphereObject.h"

void FlatWorld::build(WorldContext& app) {
//huge repeaters of code, should be optimized
    auto extens =  rp3d::Vector3(50.0f, 1.0f, 50.0f);
    auto pos = rp3d::Vector3(0.0f, -1.0f, 0.0f);

    objectManager->create<StaticBoxObject>(
        app.physics(),
        app.physicsWorld(),
        extens,
        pos,
        100.0f, 2.0f, 100.0f, DARKGRAY
    );

    objectManager->create<BoxObject>(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS,
        1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED
    );

    objectManager->create<SphereObject>(
        app.physics(),
        app.physicsWorld(),
        1.0f, 1.0f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f),
        BLUE
    );
}

void FlatWorld::renderBackground(const WorldContext& app) const {
    DrawCube(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, DARKGRAY);
    DrawCubeWires(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, BLACK);

    Vector3 boxPos = objectManager->objects[1]->getRenderPosition();    //need to add id in object and search function in ObjectManager. cauz index is sucks
    DrawCube(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);

    Vector3 spherePos = objectManager->objects[2]->getRenderPosition();
    DrawSphere(spherePos, SPHERE_RADIUS, BLUE);
}
