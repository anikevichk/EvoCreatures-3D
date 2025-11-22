#include "TerrainWorld.h"
#include "../constants.h"
#include <raylib.h>
#include <cmath>

static float GetTerrainHeight(int gx, int gz) {
    float x = gx * TERRAIN_CELL_SIZE * 0.3f;
    float z = gz * TERRAIN_CELL_SIZE * 0.3f;

    float h = std::sinf(x) * 1.5f + std::cosf(z) * 1.5f;
    return h;
}

void TerrainWorld::build(AppState& app) {
    const float baseY = -3.0f;

    rp3d::Transform groundTr(
        rp3d::Vector3(0.0f, 0.0f, 0.0f),
        rp3d::Quaternion::identity()
    );
    rp3d::RigidBody* groundBody = app.world->createRigidBody(groundTr);
    groundBody->setType(rp3d::BodyType::STATIC);

    for (int gx = -TERRAIN_SIZE_X/2; gx < TERRAIN_SIZE_X/2; ++gx) {
        for (int gz = -TERRAIN_SIZE_Z/2; gz < TERRAIN_SIZE_Z/2; ++gz) {

            float h = GetTerrainHeight(gx, gz);
            float boxHeight = 1.0f + h;
            if (boxHeight < 0.3f) boxHeight = 0.3f;
            float halfHeight = boxHeight * 0.5f;

            float centerX = gx * TERRAIN_CELL_SIZE;
            float centerZ = gz * TERRAIN_CELL_SIZE;
            float centerY = baseY + halfHeight;

            rp3d::Vector3 halfExt(
                TERRAIN_CELL_SIZE * 0.5f,
                halfHeight,
                TERRAIN_CELL_SIZE * 0.5f
            );

            rp3d::BoxShape* cellShape =
                app.physicsCommon.createBoxShape(halfExt);

            rp3d::Transform localTr(
                rp3d::Vector3(centerX, centerY, centerZ),
                rp3d::Quaternion::identity()
            );

            groundBody->addCollider(cellShape, localTr);
        }
    }

    app.box.createBox(app.physicsCommon, app.world,
                      BOX_HALF_EXTENTS, 1.0f,
                      rp3d::Vector3(0.0f, 5.0f, 0.0f));
}

void TerrainWorld::renderBackground(const AppState&) const {
    const float baseY = -3.0f;

    for (int gx = -TERRAIN_SIZE_X/2; gx < TERRAIN_SIZE_X/2; ++gx) {
        for (int gz = -TERRAIN_SIZE_Z/2; gz < TERRAIN_SIZE_Z/2; ++gz) {

            float h = GetTerrainHeight(gx, gz);
            float boxHeight = 1.0f + h;
            if (boxHeight < 0.3f) boxHeight = 0.3f;
            float halfHeight = boxHeight * 0.5f;

            float centerX = gx * TERRAIN_CELL_SIZE;
            float centerZ = gz * TERRAIN_CELL_SIZE;
            float centerY = baseY + halfHeight;

            Vector3 center = { centerX, centerY, centerZ };

            DrawCube     (center,
                          TERRAIN_CELL_SIZE,
                          boxHeight,
                          TERRAIN_CELL_SIZE,
                          DARKGREEN);
            DrawCubeWires(center,
                          TERRAIN_CELL_SIZE,
                          boxHeight,
                          TERRAIN_CELL_SIZE,
                          BLACK);
        }
    }
}
