/*
Author: Katsyaryna Anikevich
Description: Genetic algorithm tuning constants (no magic numbers).
*/
#ifndef GENETIC_EVOLUTION_CONSTANTS_H
#define GENETIC_EVOLUTION_CONSTANTS_H

#include "../neuralNetwork/NeuralNetworkConstants.h"

namespace GaConst{
    static constexpr int POPULATION_SIZE = 30;
    static constexpr int GENERATIONS = 50;

    static constexpr float GENERATION_TIME = 8.0f;
    static constexpr float DT = 1.0f / 60.0f;

    static constexpr float MUTATION_RATE = 0.20f;
    static constexpr float CROSSOVER_RATE = 0.70f;

    static constexpr int TOURNAMENT_K = 3;
    static constexpr int ELITISM_COUNT = 1;

    static constexpr float SPAWN_SPACING = 5.0f;
    static constexpr float SPAWN_BASE_X = 0.0f;
    static constexpr float SPAWN_BASE_Y = 3.0f;
    static constexpr float SPAWN_BASE_Z = 0.0f;

    static constexpr float MIN_SIZE = 0.5f;
    static constexpr float MAX_SIZE = 3.00f;
    static constexpr float MIN_MASS = 0.10f;
    static constexpr float MAX_MASS = 2.0f;

    static constexpr int MAX_GENES = 4;
    static constexpr int INIT_MAX_EXTRA_GENES = 2;

    static constexpr float SIZE_SCALE_MIN = 0.85f;
    static constexpr float SIZE_SCALE_MAX = 1.15f;
    static constexpr float MASS_SCALE_MIN = 0.85f;
    static constexpr float MASS_SCALE_MAX = 1.15f;

    static constexpr float OFFSET_JITTER_MIN = -0.20f;
    static constexpr float OFFSET_JITTER_MAX =  0.20f;

    static constexpr float NEW_GENE_SIZE_MIN = 0.5f;
    static constexpr float NEW_GENE_SIZE_MAX = 1.00f;
    static constexpr float NEW_GENE_MASS_MIN = 0.20f;
    static constexpr float NEW_GENE_MASS_MAX = 0.50f;
    static constexpr float NEW_GENE_OFFSET_MIN = -1.00f;
    static constexpr float NEW_GENE_OFFSET_MAX =  1.00f;

    static constexpr float TYPE_FLIP_CHANCE = 0.10f;

    static constexpr int INVALID_PARENT = -1;
    static constexpr int ROOT_GENE_INDEX = 0;

    static constexpr float WORST_FITNESS = -1e30f;

    static constexpr float HALF = 0.5f;
    static constexpr float MIN_BOX_SIDE = 1.0f;

    static constexpr float DELETE_GENE_RATE = 0.1f;
    static constexpr float SPHERE_PROB = 0.05f;
    static constexpr float BOX_ASPECT_MIN = 1.25f;
    static constexpr float BOX_AXIS_SCALE_MIN = 0.6f;
    static constexpr float BOX_AXIS_SCALE_MAX = 1.8f;


}

namespace BrainConst {
    static constexpr int DNA_SIZE = NnConst::DNA_SIZE;

    static constexpr float DNA_INIT_MIN  = NnConst::DNA_INIT_MIN;
    static constexpr float DNA_INIT_MAX  = NnConst::DNA_INIT_MAX;

    static constexpr float DNA_MUTATION_NOISE_MIN = NnConst::DNA_MUTATION_NOISE_MIN;
    static constexpr float DNA_MUTATION_NOISE_MAX = NnConst::DNA_MUTATION_NOISE_MAX;

    static constexpr float DNA_CLAMP_MIN = NnConst::DNA_CLAMP_MIN;
    static constexpr float DNA_CLAMP_MAX = NnConst::DNA_CLAMP_MAX;
}
#endif
