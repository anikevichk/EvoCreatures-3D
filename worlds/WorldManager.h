/*
 *Declaration of worlds_ manager
 *Matvii Ivashchenko
 */

#pragma once
#include <memory>
#include <vector>
#include "BaseWorld.h"

class WorldManager {
public:
    WorldManager();

    BaseWorld& current();
    const BaseWorld& current() const;

    void next();
    void prev();

private:
    std::vector<std::unique_ptr<BaseWorld>> worlds_;
    int index_ = 0;
};
