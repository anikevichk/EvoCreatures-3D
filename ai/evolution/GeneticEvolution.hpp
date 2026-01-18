/*
Author: Katsyaryna Anikevich
Description: Genetic algorithm implementation for evolving creature genomes.
*/
#ifndef GENETIC_EVOLUTION_H
#define GENETIC_EVOLUTION_H

#include <functional>
#include <random>
#include <vector>

#include "Genome.h"
#include "../../worlds/BaseWorld.h"
#include "../../worlds/Context.h"
#include "../../object/BaseObject.h"
#include "../../creatures/CreatureBuilder.h"
#include "../neuralNetwork/NeuralNetwork.h"


/*
Class: GeneticEvolution
Description: Runs GA loop:
init -> build creatures -> simulate -> evaluate fitness -> selection -> crossover -> mutation -> next generation.
*/
class GeneticEvolution{
public:
    GeneticEvolution( BaseWorld& world, Context& context );
    void run();

    void setFitnessCriteria(const std::function<float(const BaseObject &)> &fitness_function) {
        fitnessFunction_ = fitness_function;
    }
    Genome getBestGenome() const { return bestGenome_; }
    float getBestFitness() const { return bestFitness_; }

    void start();
    void step(float dt);
    void control(float dt);

private:
    float elapsed_ = 0.0f;
    int generation_ = 0;

    struct MuscleRange { int start = 0; int count = 0; };

    std::vector<NeuralNetwork> brains_;
    std::vector<MuscleRange> muscleRanges_;

    void initPopulation();
    void spawnPopulation();
    void simulateOneGeneration();
    void evaluateFitness();
    size_t tournamentSelect();
    Genome crossover( const Genome& parent_a, const Genome& parent_b );
    void mutate( Genome& genome );

    static void normalizeGenome( Genome& genome );

    BaseWorld& world_;
    Context& context_;

    std::function<float( const BaseObject& )> fitnessFunction_;

    std::vector<Genome> population_;
    std::vector<float> fitness_;

    std::vector<CreatureInstance> instances_;
    std::vector<Vector3> startPositions_;

    Genome bestGenome_;
    float bestFitness_;

    std::mt19937 rng_;
};

#endif
