#include "FlatWorld.h"
#include "../constants.h"
#include <raylib.h>

void FlatWorld::build(AppState& app) {
    rp3d::Transform floorTransform(
        rp3d::Vector3(0.0f, -1.0f, 0.0f),
        rp3d::Quaternion::identity()
    );
    rp3d::RigidBody* floorBody = app.world->createRigidBody(floorTransform);
    floorBody->setType(rp3d::BodyType::STATIC);

    rp3d::BoxShape* floorShape =
        app.physicsCommon.createBoxShape(rp3d::Vector3(50.0f, 1.0f, 50.0f));
    floorBody->addCollider(floorShape, rp3d::Transform::identity());

    app.box.createBox(app.physicsCommon, app.world,
                      BOX_HALF_EXTENTS, 1.0f,
                      rp3d::Vector3(0.0f, 5.0f, 0.0f));
}

void FlatWorld::renderBackground(const AppState&) const {
    DrawCube     (Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, DARKGRAY);
    DrawCubeWires(Vector3{ 0.0f, -1.0f, 0.0f }, 100.0f, 2.0f, 100.0f, BLACK);
}
