#pragma once
#include <vector>
#include "../worlds/BaseWorld.h"
#include "Genome.h"

class EvolutionManager {
public:
    EvolutionManager();

    void onWorldChanged(BaseWorld& world,Context& app);
    void update(BaseWorld& world, float dt);

    bool generationFinished() const;
    void nextGeneration(BaseWorld& world, Context& app);

private:
    void spawnCreatures(BaseWorld& world, Context& app);
    void updateFitness(BaseWorld& world);

    void select();
    void reproduce();
    void mutate(Genome& g);

private:
    std::vector<Genome> population_;
    std::vector<float> fitness_;

    float elapsed_ = 0.f;
    float generationTime_ = 10.f;

    int populationSize_ = 10;
};
