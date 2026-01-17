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

private:
    std::vector<std::unique_ptr<BaseWorld>> worlds_;
    int index_ = 0;
};
