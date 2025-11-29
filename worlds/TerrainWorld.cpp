#include "TerrainWorld.h"
#include "../constants.h"
#include <raylib.h>
#include <cmath>
#include "../AppState.h"
#include "../object/StaticBoxObject.h"
#include "../object/BoxObject.h"
#include "../object/SphereObject.h"

static float GetTerrainHeight(int gx, int gz) {
    float x = gx * TERRAIN_CELL_SIZE * 0.3f;
    float z = gz * TERRAIN_CELL_SIZE * 0.3f;

    float h = std::sinf(x) * 1.5f + std::cosf(z) * 1.5f;
    return h;
}

void TerrainWorld::build(WorldContext& app) {
    const float baseY = -3.0f;

    objectManager->create<StaticBoxObject>(
        app.physics(),
        app.physicsWorld(),
        rp3d::Vector3(TERRAIN_CELL_SIZE * 0.5f, 0.5f, TERRAIN_CELL_SIZE * 0.5f),
        rp3d::Vector3(0.0f, baseY, 0.0f),
        100.0f, 2.0f, 10.0f, DARKGREEN);

    objectManager->create<SphereObject>(
        app.physics(),
        app.physicsWorld(),
        1.0f, 1.0f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f),
         RED);

    objectManager->create<BoxObject>(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS, 1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);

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

            Vector3 center = { centerX, centerY, centerZ };


            objectManager->create<StaticBoxObject>(app.physics(),
                app.physicsWorld(),
                halfExt,
                rp3d::Vector3(centerX, centerY, centerZ),
                TERRAIN_CELL_SIZE,
                boxHeight,
                TERRAIN_CELL_SIZE,
                DARKGREEN,
                center);
        }
    }


}

    void TerrainWorld::renderBackground(const WorldContext& app) const {
    // const float baseY = -3.0f;
    //
    // for (int gx = -TERRAIN_SIZE_X / 2; gx < TERRAIN_SIZE_X / 2; ++gx) {
    //     for (int gz = -TERRAIN_SIZE_Z / 2; gz < TERRAIN_SIZE_Z / 2; ++gz) {
    //         float h = GetTerrainHeight(gx, gz);
    //         float boxHeight = 1.0f + h;
    //         if (boxHeight < 0.3f) boxHeight = 0.3f;
    //         float halfHeight = boxHeight * 0.5f;
    //
    //         float centerX = gx * TERRAIN_CELL_SIZE;
    //         float centerZ = gz * TERRAIN_CELL_SIZE;
    //         float centerY = baseY + halfHeight;
    //
    //         Vector3 center = { centerX, centerY, centerZ };
    //
    //         DrawCube(center,
    //                  TERRAIN_CELL_SIZE,
    //                  boxHeight,
    //                  TERRAIN_CELL_SIZE,
    //                  DARKGREEN);
    //         DrawCubeWires(center,
    //                      TERRAIN_CELL_SIZE,
    //                      boxHeight,
    //                      TERRAIN_CELL_SIZE,
    //                      BLACK);
    //
    //     }
    // }
    //
    // Vector3 boxPos = objectManager->objects[2]->getRenderPosition();    //need to add id in object and search function in ObjectManager. cauz index is sucks
    // DrawCube(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);
    // DrawCubeWires(boxPos, BOX_SIZE, BOX_SIZE, BOX_SIZE, BLACK);
    //
    // Vector3 spherePos = objectManager->objects[1]->getRenderPosition();
    // DrawSphere(spherePos, SPHERE_RADIUS, BLUE);

    objectManager->drawAll();

}
