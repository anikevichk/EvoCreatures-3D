/*
 *Declaration of worlds_ manager
 *Matvii Ivashchenko
 */

#pragma once
#include <memory>
#include <vector>
#include "BaseWorld.h"
#include "../evolution/EvolutionManager.h"

class WorldManager {
public:
    WorldManager();

    BaseWorld& current();
    const BaseWorld& current() const;

    void next();
    void prev();
    void update(float dt);

private:
    std::vector<std::unique_ptr<BaseWorld>> worlds_;
    EvolutionManager evolution;
    int index_ = 0;
};
