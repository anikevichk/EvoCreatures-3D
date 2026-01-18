#include "EvolutionManager.h"
#include <cstdlib>
#include <algorithm>
#include <numeric>

#include "../creatures/CreatureBuilder.h"
#include "../Constants.h"


using namespace std;

static float frand(float a, float b) {
    return a + (b - a) * (float(rand()) / RAND_MAX);
}

EvolutionManager::EvolutionManager() {
    population_.resize(populationSize_);
    fitness_.resize(populationSize_, 0.f);

    for (auto& genome : population_) {

        genome.genes.clear();
        genome.muscles.clear();

        Gene root;
        root.type = ShapeType::Cube;
        root.sides = {1.0f, 2.0f, 1.0f};
        root.extents = {1.0f, 1.0f, 1.0f};
        root.mass = 1.0f;
        root.parent = -1;
        root.offset = {0, 0, 0};
        //
        // Gene root;
        // root.type = ShapeType::Sphere;
        // root.size = 0.7f ;
        // root.mass = 1.0f;
        // root.parent = 0;
        // root.offset = {1.5f, -1.0f, 1.0f};

        genome.genes.push_back(root);

        //
        // Gene leg1;
        // leg1.type = ShapeType::Cube;
        // leg1.sides = {1.0f, 1.0f, 2.0f};
        // leg1.extents = {1.0f, 1.0f, 1.0f};
        // leg1.mass = 0.2f;
        // leg1.parent = 0;
        // leg1.offset = {0.0f, -2.0f, 0.0f};

        Gene leg1;
        leg1.type = ShapeType::Sphere;
        leg1.size = 0.7f ;
        leg1.mass = 0.2f;
        leg1.parent = 0;
        leg1.offset = {0.0f, 1.6f, 0.0f};

        genome.genes.push_back(leg1);

        // Gene leg2 = leg1;
        // leg2.offset = {0.0f, -1.0f, 0.0f};
        //
        // genome.genes.push_back(leg2);
        genome.muscles.push_back({0, 1});


        // genome.muscles.push_back({0, 2});
    }
}


void EvolutionManager::onWorldChanged(BaseWorld& world, Context& app) {
    elapsed_ = 0.f;
    world.objectManager_->clearObjects();
    spawnCreatures(world, app);
}

void EvolutionManager::update(BaseWorld& world, float dt) {
    elapsed_ += dt;
    updateFitness(world);
}

bool EvolutionManager::generationFinished() const {
    return elapsed_ >= generationTime_;
}

void EvolutionManager::nextGeneration(BaseWorld& world, Context& app) {
    select();
    reproduce();

    world.objectManager_->clearObjects();
    spawnCreatures(world, app);

    elapsed_ = 0.f;
}



void EvolutionManager::spawnCreatures(BaseWorld& world, Context& app) {

    const float spacing = 5.0f;
    Vector3 basePos = {0.f, 3.f, 0.f};

    int index = 0;
    for (const auto& genome : population_) {

        Vector3 pos = {
            basePos.x + index * spacing,
            basePos.y,
            basePos.z
        };

        CreatureBuilder::build(
            genome,
            world,
            pos,
            app
        );

        ++index;
    }
}

void EvolutionManager::updateFitness(BaseWorld& world) {
    for (size_t i = 0; i < fitness_.size(); ++i) {
        fitness_[i] = elapsed_;
    }
}

void EvolutionManager::select() {
    vector<size_t> idx(population_.size());
    iota(idx.begin(), idx.end(), 0);

    sort(idx.begin(), idx.end(), [&](size_t a, size_t b) {
        return fitness_[a] > fitness_[b];
    });

    vector<Genome> newPop;
    for (size_t i = 0; i < population_.size() / 2; ++i)
        newPop.push_back(population_[idx[i]]);

    population_ = newPop;
}

void EvolutionManager::reproduce() {
    size_t current = population_.size();

    while (population_.size() < populationSize_) {
        Genome child = population_[rand() % current];
        mutate(child);
        population_.push_back(child);
    }

    fitness_.assign(populationSize_, 0.f);
}

void EvolutionManager::mutate(Genome& g) {
    if (g.genes.empty()) return;

    int i = rand() % g.genes.size();
    g.genes[i].size *= frand(0.9f, 1.1f);

    if (frand(0, 1) < 0.3f) {
        Gene newGene;
        newGene.type = (rand() % 2) ? ShapeType::Cube : ShapeType::Sphere;
        newGene.size = frand(0.2f, 0.6f);
        newGene.mass = 0.5f;
        newGene.parent = rand() % g.genes.size();
        newGene.offset = {frand(-1, 1), frand(-1, 1), frand(-1, 1)};
        g.genes.push_back(newGene);
    }
}
