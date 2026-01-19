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
    auto& w = *worlds_[index_];
    w.muscles_.clear();

    index_ = (index_ + 1) % worlds_.size();
}

void WorldManager::prev(Context& app) {
    auto& w = *worlds_[index_];
    w.muscles_.clear();

    index_ = (index_ - 1 + worlds_.size()) % worlds_.size();
}



