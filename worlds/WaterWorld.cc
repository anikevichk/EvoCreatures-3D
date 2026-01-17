/*
 *Implementation of water world_ with water object and usage of special physics
 *Katsyaryna Anikevich
 */

#include "WaterWorld.h"
#include "../Constants.h"
#include <raylib.h>
#include "../object/StaticBoxObject.h"
#include "../object/BoxObject.h"
#include "../object/SphereObject.h"
#include "../object/WaterObject.h"

void WaterWorld::build(Context& app) {

    app.evolution_.spawnCreatures(*this, app);

    objectManager_->create<StaticBoxObject>(
        app.physics(),
        app.physicsWorld(),
        rp3d::Vector3(50.0f, 1.0f, 50.0f),
        rp3d::Vector3(0.0f, -4.0f, 0.0f),
        100.0f, 2.0f, 100.0f, DARKGRAY);

    objectManager_->create<BoxObject>(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS, 0.7f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);

    objectManager_->create<SphereObject>(
        app.physics(),
        app.physicsWorld(),
        1.0f, 0.7f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f),
         RED);

    objectManager_->create<WaterObject>(
        app.physics(),
        app.physicsWorld(),
        rp3d::Vector3(0, WATER_CENTER_Y, 0),
        rp3d::Vector3(50, WATER_HEIGHT / 2.0f, 50),
        Color{0, 100, 255, 150});

}

void WaterWorld::renderBackground(const Context&) const {
    objectManager_->drawAll();
}


void WaterWorld::updatePhysicsExtras(Context& app, float dt) {

    WaterParams wp{
        WATER_SURFACE_Y,
        BOX_VOLUME,
        1.0f,
        4.0f,
        9.81f
    };

    objectManager_->getObjects()[1]->applyWaterPhysics(wp);
    objectManager_->getObjects()[2]->applyWaterPhysics(wp);

}
