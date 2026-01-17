/*
 *Implementation of class which manages all worlds_
 *Matvii Ivashchenko
 */

#include "WorldManager.h"
#include "FlatWorld.h"
#include "TerrainWorld.h"
#include "WaterWorld.h"
using namespace std;

WorldManager::WorldManager() {
    /* it should be absolutely temporary implementation
     * in future I`d like to add world_ Factory and macros
     * for auto-detection so adding new world_ would be as easy
     * as simply adding new class of world_
     */
    worlds_.emplace_back(make_unique<FlatWorld>());
    worlds_.emplace_back(make_unique<TerrainWorld>());
    worlds_.emplace_back(make_unique<WaterWorld>());
}

BaseWorld& WorldManager::current() {
    return *worlds_[index_];
}

const BaseWorld& WorldManager::current() const {
    return *worlds_[index_];
}

void WorldManager::next(Context& app) {
    worlds_[index_]->objectManager_->clearObjects();
    index_ = (index_ + 1) % worlds_.size();
    evolution.onWorldChanged(current(), app);
}

void WorldManager::prev(Context& app) {
    worlds_[index_]->objectManager_->clearObjects();
    index_ = (index_ - 1 + worlds_.size()) % worlds_.size();
    evolution.onWorldChanged(current(), app);
}

void WorldManager::update(float dt, Context& app) {
    auto& world = current();

    evolution.update(world, dt);

    if (evolution.generationFinished()) {
        world.objectManager_->clearObjects();
        evolution.nextGeneration(world, app);
    }

}

