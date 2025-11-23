//
// Created by mivashch on 11/23/25.
//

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
    std::vector<std::unique_ptr<BaseWorld>> worlds;
    int index = 0;
};
