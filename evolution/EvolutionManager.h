#pragma once
#include "../worlds/BaseWorld.h"

class EvolutionManager {
public:
    void spawnCreatures(BaseWorld& world);
    void updateFitness(float dt);
    bool generationFinished() const;
    void nextGeneration();
};
