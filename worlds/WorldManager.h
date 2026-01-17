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

    void next(Context& app);
    void prev(Context& app);
    void update(float dt, Context& app);

private:
    std::vector<std::unique_ptr<BaseWorld>> worlds_;
    EvolutionManager evolution;
    int index_ = 0;
};
