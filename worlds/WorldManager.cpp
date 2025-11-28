#include "WorldManager.h"
#include "FlatWorld.h"
#include "TerrainWorld.h"
#include "WaterWorld.h"

WorldManager::WorldManager() {
    /* it should be absolutely temporary implementation
     * in future I`d like to add world Factory and macros
     * for auto-detection so adding new world would be as easy
     * as simply adding new class of world
     */
    worlds.emplace_back(std::make_unique<FlatWorld>());
    worlds.emplace_back(std::make_unique<TerrainWorld>());
    worlds.emplace_back(std::make_unique<WaterWorld>());
}

BaseWorld& WorldManager::current() {
    return *worlds[index];
}

const BaseWorld& WorldManager::current() const {
    return *worlds[index];
}

void WorldManager::next() {
    worlds[index]->objectManager->objects.clear();
    index = (index + 1) % worlds.size();
}

void WorldManager::prev() {
    worlds[index]->objectManager->objects.clear();
    index = (index - 1 + worlds.size()) % worlds.size();
}
