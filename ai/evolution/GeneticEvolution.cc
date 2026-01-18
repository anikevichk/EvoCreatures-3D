/*
Author: Katsyaryna Anikevich
Description: Genetic algorithm implementation (selection/crossover/mutation/simulation).
*/
#include <algorithm>
#include <cmath>

#include "../../SpawnUtils.h"
#include "GeneticEvolution.hpp"
#include "GeneticEvolutionConstants.h"

using namespace std;

float randFloat( mt19937& rng, float min_value, float max_value ){
    return uniform_real_distribution<float>( min_value, max_value )( rng );
}

int randInt( mt19937& rng, int min_value, int max_value ){
    return uniform_int_distribution<int>( min_value, max_value )( rng );
}

static void initBrainDna(mt19937& rng, Genome& genome) {
    genome.brainDna.resize(BrainConst::DNA_SIZE);
    for (float& dnaValue : genome.brainDna) {
        dnaValue = randFloat(rng, BrainConst::DNA_INIT_MIN, BrainConst::DNA_INIT_MAX);
    }
}

static void crossoverBrainDna(mt19937& rng, Genome& child, const Genome& parentB) {
    if (child.brainDna.size() != parentB.brainDna.size())
        return;

    for (size_t i = 0; i < child.brainDna.size(); ++i) {
        if (randFloat(rng, 0.0f, 1.0f) < 0.5f) {
            child.brainDna[i] = parentB.brainDna[i];
        }
    }
}

static void mutateBrainDna(mt19937& rng, Genome& genome, float mutationRate) {
    for (float& dnaValue : genome.brainDna) {
        if (randFloat(rng, 0.0f, 1.0f) < mutationRate) {
            dnaValue += randFloat(rng, BrainConst::DNA_MUTATION_NOISE_MIN, BrainConst::DNA_MUTATION_NOISE_MAX);
            dnaValue = clamp(dnaValue, BrainConst::DNA_CLAMP_MIN, BrainConst::DNA_CLAMP_MAX);
        }
    }
}

GeneticEvolution::GeneticEvolution( BaseWorld& world, Context& context )
    : world_( world ), context_( context ), bestFitness_( GaConst::WORST_FITNESS ), rng_( random_device{}() ){
        fitness_.resize( GaConst::POPULATION_SIZE, 0.0f );
}


void GeneticEvolution::run(){
    initPopulation();

    for( int generation = 0; generation < GaConst::GENERATIONS; generation++ ){
        spawnPopulation();
        simulateOneGeneration();
        evaluateFitness();

        vector<Genome> next_population;
        next_population.reserve( GaConst::POPULATION_SIZE );

        vector<float> fitness_copy = fitness_;

        for( int elite_i = 0; elite_i < GaConst::ELITISM_COUNT; elite_i++ ){
            const auto best_it = max_element( fitness_copy.begin(), fitness_copy.end() );
            const int best_index = static_cast<int>( distance( fitness_copy.begin(), best_it ) );

            next_population.push_back( population_[ best_index ] );
            fitness_copy[ best_index ] = GaConst::WORST_FITNESS;
        }

        while( static_cast<int>(next_population.size()) < GaConst::POPULATION_SIZE ){
            const Genome& parent_a = population_[ tournamentSelect() ];
            const Genome& parent_b = population_[ tournamentSelect() ];

            Genome child = parent_a;

            if( randFloat( rng_, 0.0f, 1.0f ) < GaConst::CROSSOVER_RATE )
                child = crossover( parent_a, parent_b );

            mutate( child );
            next_population.push_back( child );
        }

        population_ = std::move( next_population );
        fill( fitness_.begin(), fitness_.end(), 0.0f );
    }
}

void GeneticEvolution::initPopulation(){
    if( !population_.empty() )
        return;

    population_.resize( GaConst::POPULATION_SIZE );

    for( Genome& genome : population_ ){
        genome.genes.clear();

        Gene root_gene{};
        root_gene.type = ( randFloat( rng_, 0.0f, 1.0f ) < 0.5f ) ? ShapeType::Cube : ShapeType::Sphere;
        root_gene.size = randFloat( rng_, GaConst::MIN_SIZE, GaConst::MAX_SIZE );
        root_gene.mass = randFloat( rng_, GaConst::MIN_MASS, GaConst::MAX_MASS );
        root_gene.parent = GaConst::INVALID_PARENT;
        root_gene.offset = { 1.0f, 1.0f, 1.0f };

        root_gene.extents = rp3d::Vector3(
            root_gene.size * GaConst::HALF,
            root_gene.size * GaConst::HALF,
            root_gene.size * GaConst::HALF
        );

        genome.genes.push_back( root_gene );

        constexpr int max_extra = GaConst::INIT_MAX_EXTRA_GENES;
        const int extra_count = randInt( rng_, 0, max_extra );

        for( int j = 0; j < extra_count; j++ ){
            if( static_cast<int>(genome.genes.size()) >= GaConst::MAX_GENES )
                break;

            Gene g{};
            g.type = ( randFloat( rng_, 0.0f, 1.0f ) < 0.5f ) ? ShapeType::Cube : ShapeType::Sphere;
            g.size = randFloat( rng_, GaConst::NEW_GENE_SIZE_MIN, GaConst::NEW_GENE_SIZE_MAX );
            g.mass = randFloat( rng_, GaConst::NEW_GENE_MASS_MIN, GaConst::NEW_GENE_MASS_MAX );
            g.parent = randInt( rng_, 0, static_cast<int>(genome.genes.size()) - 1 );
            g.offset = {
                randFloat( rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX ),
                randFloat( rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX ),
                randFloat( rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX )
            };

            genome.genes.push_back( g );
        }

        normalizeGenome( genome );
        genome.muscles.clear();
        for (int i = 1; i < static_cast<int>(genome.genes.size()); ++i) {
            genome.muscles.push_back({ genome.genes[i].parent, i });
        }

        initBrainDna(rng_, genome);
    }

    bestGenome_ = population_[ 0 ];
}


void GeneticEvolution::spawnPopulation() {
    auto* pw = context_.physicsWorld();
    if (!pw) return;

    for (rp3d::Joint* j : world_.joints_) {
        if (j) pw->destroyJoint(j);
    }
    world_.joints_.clear();
    world_.muscles_.clear();
    world_.jointDebug_.clear();
    world_.objectManager_->clearObjects(pw);

    world_.build(context_);

    instances_.clear();
    startPositions_.clear();
    instances_.reserve(GaConst::POPULATION_SIZE);
    startPositions_.reserve(GaConst::POPULATION_SIZE);

    const Vector3 base_pos = { GaConst::SPAWN_BASE_X, GaConst::SPAWN_BASE_Y, GaConst::SPAWN_BASE_Z };
    const int n = GaConst::POPULATION_SIZE;

    CircleSpawn cs{10.f, 0.20f, 1.0f};
    SpawnShape shape = cs;

    Vector3 center = { 0.0f, base_pos.y, 0.0f };

    for (int i = 0; i < n; ++i) {
        Vector3 off = spawnPosition(i, n, shape, 0.0f);
        Vector3 spawn_pos = { center.x + off.x, center.y, center.z + off.z };

        startPositions_.push_back(spawn_pos);
        instances_.push_back(CreatureBuilder::build(population_[i], world_, spawn_pos, context_));
    }

    TraceLog(LOG_INFO, "spawned instances=%d objects=%d joints=%d",
         (int)instances_.size(),
         (int)world_.objectManager_->getObjects().size(),
         (int)world_.joints_.size());

}


void GeneticEvolution::simulateOneGeneration() const {
    for( float t = 0.0f; t < GaConst::GENERATION_TIME; t += GaConst::DT ){
        if( context_.physicsWorld() )
            context_.physicsWorld()->update( GaConst::DT );

        world_.updatePhysicsExtras( context_, GaConst::DT );
    }
}

void GeneticEvolution::evaluateFitness() {
    for (int i = 0; i < GaConst::POPULATION_SIZE; i++) {
        float fitnessValue = 0.0f;

        const int rootIndex = instances_[i].rootIndex;

        const auto& objects = world_.objectManager_->getObjects();
        if (rootIndex >= 0 && rootIndex < static_cast<int>(objects.size())) {
            const BaseObject& rootObject = *world_.objectManager_->getObject(rootIndex);

            if (fitnessFunction_) {
                fitnessValue = fitnessFunction_(rootObject);
            } else {
                Vector3 currentPos = rootObject.getRenderPosition();
                Vector3 startPos   = startPositions_[i];

                const float dx = currentPos.x - startPos.x;
                const float dy = currentPos.y - startPos.y;
                const float dz = currentPos.z - startPos.z;

                fitnessValue = sqrt(dx * dx + dy * dy + dz * dz);
            }
        }

        fitness_[i] = fitnessValue;

        if (fitnessValue > bestFitness_) {
            bestFitness_ = fitnessValue;
            bestGenome_  = population_[i];
        }
    }
}

size_t GeneticEvolution::tournamentSelect(){
    size_t best = static_cast<size_t>(randInt(rng_, 0, GaConst::POPULATION_SIZE - 1));

    for( int j = 1; j < GaConst::TOURNAMENT_K; j++ ){
        size_t cand = static_cast<size_t>(randInt(rng_, 0, GaConst::POPULATION_SIZE - 1));

        if( fitness_[ cand ] > fitness_[ best ] )
            best = cand;
    }

    return best;
}

Genome GeneticEvolution::crossover( const Genome& parent_a, const Genome& parent_b ){
    Genome child = parent_a;

    const int n = static_cast<int>(min(parent_a.genes.size(), parent_b.genes.size()));

    for( int i = 0; i < n; i++ ){
        if( randFloat( rng_, 0.0f, 1.0f ) < 0.5f ){
            child.genes[ i ].type = parent_b.genes[ i ].type;
            child.genes[ i ].size = parent_b.genes[ i ].size;
            child.genes[ i ].mass = parent_b.genes[ i ].mass;
            child.genes[ i ].offset = parent_b.genes[ i ].offset;
        }
    }

    crossoverBrainDna(rng_, child, parent_b);
    normalizeGenome( child );
    return child;
}

void GeneticEvolution::mutate( Genome& genome ){
    for( Gene& gene : genome.genes ){
        if( randFloat( rng_, 0.0f, 1.0f ) < GaConst::MUTATION_RATE ){
            gene.size *= randFloat( rng_, GaConst::SIZE_SCALE_MIN, GaConst::SIZE_SCALE_MAX );
            gene.mass *= randFloat( rng_, GaConst::MASS_SCALE_MIN, GaConst::MASS_SCALE_MAX );

            gene.offset.x += randFloat( rng_, GaConst::OFFSET_JITTER_MIN, GaConst::OFFSET_JITTER_MAX );
            gene.offset.y += randFloat( rng_, GaConst::OFFSET_JITTER_MIN, GaConst::OFFSET_JITTER_MAX );
            gene.offset.z += randFloat( rng_, GaConst::OFFSET_JITTER_MIN, GaConst::OFFSET_JITTER_MAX );

            if( randFloat( rng_, 0.0f, 1.0f ) < GaConst::TYPE_FLIP_CHANCE ){
                gene.type = ( gene.type == ShapeType::Cube ) ? ShapeType::Sphere : ShapeType::Cube;
            }
        }
    }

    if( genome.genes.size() < static_cast<size_t>(GaConst::MAX_GENES) ){
        if( randFloat( rng_, 0.0f, 1.0f ) < GaConst::MUTATION_RATE ){
            Gene new_gene{};
            new_gene.type = ( randFloat( rng_, 0.0f, 1.0f ) < 0.5f ) ? ShapeType::Cube : ShapeType::Sphere;
            new_gene.size = randFloat( rng_, GaConst::NEW_GENE_SIZE_MIN, GaConst::NEW_GENE_SIZE_MAX );
            new_gene.mass = randFloat( rng_, GaConst::NEW_GENE_MASS_MIN, GaConst::NEW_GENE_MASS_MAX );
            new_gene.parent = randInt( rng_, 0, static_cast<int>(genome.genes.size()) - 1 );
            new_gene.offset = {
                randFloat( rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX ),
                randFloat( rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX ),
                randFloat( rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX )
            };

            genome.genes.push_back( new_gene );
        }
    }

    mutateBrainDna(rng_, genome, GaConst::MUTATION_RATE);
    normalizeGenome( genome );
}

void GeneticEvolution::normalizeGenome( Genome& genome ) {
    if( genome.genes.empty() )
        return;

    genome.genes[ GaConst::ROOT_GENE_INDEX ].parent = GaConst::INVALID_PARENT;
    genome.genes[ GaConst::ROOT_GENE_INDEX ].offset = { 0, 0, 0 };

    for( size_t i = 0; i < genome.genes.size(); i++ ){
        Gene& gene = genome.genes[ i ];

        gene.extents = rp3d::Vector3(gene.size * 0.5f, gene.size * 0.5f, gene.size * 0.5f);
        gene.sides = rp3d::Vector3(gene.extents.x * 2.0f, gene.extents.y * 2.0f, gene.extents.z * 2.0f);
        gene.size = clamp( gene.size, GaConst::MIN_SIZE, GaConst::MAX_SIZE );
        gene.mass = clamp( gene.mass, GaConst::MIN_MASS, GaConst::MAX_MASS );

        gene.extents = rp3d::Vector3( gene.size * GaConst::HALF, gene.size * GaConst::HALF, gene.size * GaConst::HALF );

        if (i > 0) {
            gene.parent = clamp(gene.parent, 0, static_cast<int>(i) - 1);
        }
    }
}

void GeneticEvolution::start() {
    initPopulation();
    spawnPopulation();
    elapsed_ = 0.0f;
    generation_ = 0;
}

void GeneticEvolution::step(float dt) {
    elapsed_ += dt;
    if (elapsed_ < GaConst::GENERATION_TIME) return;

    evaluateFitness();

    vector<Genome> next_population;
    next_population.reserve(GaConst::POPULATION_SIZE);

    vector<float> fitness_copy = fitness_;

    for (int elite_i = 0; elite_i < GaConst::ELITISM_COUNT; elite_i++) {
        const auto best_it = max_element(fitness_copy.begin(), fitness_copy.end());
        const int best_index = static_cast<int>(distance(fitness_copy.begin(), best_it));
        next_population.push_back(population_[best_index]);
        fitness_copy[best_index] = GaConst::WORST_FITNESS;
    }

    while (static_cast<int>(next_population.size()) < GaConst::POPULATION_SIZE) {
        const Genome& parent_a = population_[tournamentSelect()];
        const Genome& parent_b = population_[tournamentSelect()];

        Genome child = parent_a;
        if (randFloat(rng_, 0.0f, 1.0f) < GaConst::CROSSOVER_RATE)
            child = crossover(parent_a, parent_b);

        mutate(child);
        next_population.push_back(child);
    }

    population_ = std::move(next_population);
    fill(fitness_.begin(), fitness_.end(), 0.0f);

    spawnPopulation();
    elapsed_ = 0.0f;
    generation_++;
}
