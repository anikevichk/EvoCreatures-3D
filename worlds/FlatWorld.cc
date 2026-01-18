/*
 *Implementation of simple flat world_
 *Katsyaryna Anikevich
 */

#include "FlatWorld.h"
#include "../Constants.h"
#include <raylib.h>
#include "../object/StaticBoxObject.h"
#include "../object/BoxObject.h"
#include "../object/SphereObject.h"
#include "../evolution/EvolutionManager.h"

void FlatWorld::build(Context& app) {
    auto extens =  rp3d::Vector3(50.0f, 1.0f, 50.0f);
    auto pos = rp3d::Vector3(0.0f, -1.0f, 0.0f);

    app.evolution_.spawnCreatures(*this, app);

    objectManager_->create<StaticBoxObject>(
        app.physics(),
        app.physicsWorld(),
        extens,
        pos,
        100.0f, 2.0f, 100.0f, DARKGRAY
    );

    objectManager_->create<BoxObject>(
        app.physics(),
        app.physicsWorld(),
        BOX_HALF_EXTENTS,
        1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED
    );

    objectManager_->create<SphereObject>(
        app.physics(),
        app.physicsWorld(),
        1.0f, 1.0f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f),
        BLUE
    );
}

void FlatWorld::renderBackground(const Context& app) const {
    objectManager_->drawAll();
}

void FlatWorld::updatePhysicsExtras(Context& app, float dt) {
 updateMuscles(dt);
}
