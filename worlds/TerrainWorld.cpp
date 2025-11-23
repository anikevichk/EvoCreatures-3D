#include "TerrainWorld.h"
#include "../constants.h"
#include <raylib.h>
#include <cmath>
#include "../AppState.h"   // include only here!

static float GetTerrainHeight(int gx, int gz) {
    float x = gx * TERRAIN_CELL_SIZE * 0.3f;
    float z = gz * TERRAIN_CELL_SIZE * 0.3f;

    float h = std::sinf(x) * 1.5f + std::cosf(z) * 1.5f;
    return h;
}

void TerrainWorld::build(WorldContext& app) {
    const float baseY = -3.0f;

    app.box().createStaticBox(
        app.physics(),
        app.physicsWorld(),
        rp3d::Vector3(TERRAIN_CELL_SIZE * 0.5f, 0.5f, TERRAIN_CELL_SIZE * 0.5f),
        rp3d::Vector3(0.0f, baseY, 0.0f));

    app.sphere().createSphere(
        app.physics(),
        app.physicsWorld(),
        1.0f, 1.0f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f));

    for (int gx = -TERRAIN_SIZE_X / 2; gx < TERRAIN_SIZE_X / 2; ++gx) {
        for (int gz = -TERRAIN_SIZE_Z / 2; gz < TERRAIN_SIZE_Z / 2; ++gz) {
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

            app.box().createStaticBox(app.physics(), app.physicsWorld(), halfExt, rp3d::Vector3(centerX, centerY, centerZ));
        }
    }

    app.box().createBox(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS, 1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f));
}

void TerrainWorld::renderBackground(const WorldContext& app) const {
    const float baseY = -3.0f;

    for (int gx = -TERRAIN_SIZE_X / 2; gx < TERRAIN_SIZE_X / 2; ++gx) {
        for (int gz = -TERRAIN_SIZE_Z / 2; gz < TERRAIN_SIZE_Z / 2; ++gz) {
            float h = GetTerrainHeight(gx, gz);
            float boxHeight = 1.0f + h;
            if (boxHeight < 0.3f) boxHeight = 0.3f;
            float halfHeight = boxHeight * 0.5f;

            float centerX = gx * TERRAIN_CELL_SIZE;
            float centerZ = gz * TERRAIN_CELL_SIZE;
            float centerY = baseY + halfHeight;

            Vector3 center = { centerX, centerY, centerZ };

            DrawCube(center,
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

    Vector3 boxPos = app.box().getRenderPosition();
    DrawCube(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);

    float sphereRadius = 1.0f;
    Vector3 spherePos = app.sphere().getRenderPosition();
    DrawSphere(spherePos, sphereRadius, BLUE);
}
