#pragma once
#include <memory>
#include "Creature.h"
#include "../evolution/Genome.h"
#include "../worlds/BaseWorld.h"

class CreatureBuilder {
public:
    static std::unique_ptr<Creature>
    build(const Genome& genome, BaseWorld& world);
};
