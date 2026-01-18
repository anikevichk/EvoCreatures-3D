/*
Author: Katsyaryna Anikevich
Description: Genetic algorithm implementation
*/
#include <algorithm>
#include <cmath>
#include <random>
#include "../../SpawnUtils.h"
#include "GeneticEvolution.hpp"
#include "GeneticEvolutionConstants.h"
#include "../neuralNetwork/NeuralNetworkConstants.h"

using namespace std;

float randFloat(mt19937& rng, float min_value, float max_value) {
    return uniform_real_distribution<float>(min_value, max_value)(rng);
}

int randInt(mt19937& rng, int min_value, int max_value) {
    return uniform_int_distribution<int>(min_value, max_value)(rng);
}

static rp3d::Vector3 randomRectExtents(std::mt19937& rng, float halfBase) {
    for (;;) {
        float ax = randFloat(rng, GaConst::BOX_AXIS_SCALE_MIN, GaConst::BOX_AXIS_SCALE_MAX);
        float ay = randFloat(rng, GaConst::BOX_AXIS_SCALE_MIN, GaConst::BOX_AXIS_SCALE_MAX);
        float az = randFloat(rng, GaConst::BOX_AXIS_SCALE_MIN, GaConst::BOX_AXIS_SCALE_MAX);

        float geo = std::cbrt(ax * ay * az);
        ax /= geo; ay /= geo; az /= geo;

        float mx = std::max({ ax, ay, az });
        float mn = std::min({ ax, ay, az });

        if (mx / mn >= GaConst::BOX_ASPECT_MIN) {
            return rp3d::Vector3(halfBase * ax, halfBase * ay, halfBase * az);
        }
    }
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

GeneticEvolution::GeneticEvolution(BaseWorld& world, Context& context)
    : world_(world)
    , context_(context)
    , bestFitness_(GaConst::WORST_FITNESS)
    , rng_(random_device{}()) {
    fitness_.resize(GaConst::POPULATION_SIZE, 0.0f);
}

void GeneticEvolution::run() {
    initPopulation();

    for (int generation = 0; generation < GaConst::GENERATIONS; generation++) {
        spawnPopulation();
        simulateOneGeneration();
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
    }
}

void GeneticEvolution::initPopulation() {
    if (!population_.empty())
        return;

    population_.resize(GaConst::POPULATION_SIZE);

    for (Genome& genome : population_) {
        genome.genes.clear();

        // ---------- ROOT ----------
        Gene root_gene{};
        root_gene.type = (randFloat(rng_, 0.0f, 1.0f) < GaConst::SPHERE_PROB) ? ShapeType::Sphere : ShapeType::Cube;

        root_gene.size   = randFloat(rng_, GaConst::MIN_SIZE, GaConst::MAX_SIZE);
        root_gene.mass   = randFloat(rng_, GaConst::MIN_MASS, GaConst::MAX_MASS);
        root_gene.parent = GaConst::INVALID_PARENT;
        root_gene.offset = { 0.0f, 0.0f, 0.0f };

        if (root_gene.type == ShapeType::Cube) {
            root_gene.extents = randomRectExtents(rng_, root_gene.size * 0.5f);
            root_gene.size    = 2.0f * std::max({ root_gene.extents.x, root_gene.extents.y, root_gene.extents.z });
        } else {
            root_gene.extents = rp3d::Vector3(root_gene.size * 0.5f, root_gene.size * 0.5f, root_gene.size * 0.5f);
        }

        root_gene.sides = rp3d::Vector3(root_gene.extents.x * 2.0f,
                                        root_gene.extents.y * 2.0f,
                                        root_gene.extents.z * 2.0f);

        genome.genes.push_back(root_gene);

        // ---------- EXTRA GENES ----------
        constexpr int max_extra = GaConst::INIT_MAX_EXTRA_GENES;
        const int extra_count = randInt(rng_, 0, max_extra);

        for (int j = 0; j < extra_count; j++) {
            if (static_cast<int>(genome.genes.size()) >= GaConst::MAX_GENES)
                break;

            Gene g{};
            g.type = (randFloat(rng_, 0.0f, 1.0f) < GaConst::SPHERE_PROB) ? ShapeType::Sphere : ShapeType::Cube;

            g.size = randFloat(rng_, GaConst::NEW_GENE_SIZE_MIN, GaConst::NEW_GENE_SIZE_MAX);
            g.mass = randFloat(rng_, GaConst::NEW_GENE_MASS_MIN, GaConst::NEW_GENE_MASS_MAX);

            g.parent = randInt(rng_, 0, static_cast<int>(genome.genes.size()) - 1);
            g.offset = {
                randFloat(rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX),
                randFloat(rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX),
                randFloat(rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX)
            };

            if (g.type == ShapeType::Cube) {
                g.extents = randomRectExtents(rng_, g.size * 0.5f);
                g.size    = 2.0f * std::max({ g.extents.x, g.extents.y, g.extents.z });
            } else {
                g.extents = rp3d::Vector3(g.size * 0.5f, g.size * 0.5f, g.size * 0.5f);
            }

            g.sides = rp3d::Vector3(g.extents.x * 2.0f, g.extents.y * 2.0f, g.extents.z * 2.0f);

            genome.genes.push_back(g);
        }

        normalizeGenome(genome);

        // muscles: parent->child links
        genome.muscles.clear();
        for (int i = 1; i < static_cast<int>(genome.genes.size()); ++i) {
            genome.muscles.push_back({ genome.genes[i].parent, i });
        }

        initBrainDna(rng_, genome);
    }

    bestGenome_ = population_[0];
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

    CircleSpawn cs{ 30.f, 0.20f, 1.0f };
    SpawnShape shape = cs;

    Vector3 center = { 0.0f, base_pos.y, 0.0f };

    brains_.clear();
    brains_.resize(n);
    muscleRanges_.clear();
    muscleRanges_.resize(n);

    for (int i = 0; i < n; ++i) {
        Vector3 off = spawnPosition(i, n, shape, 0.0f);
        Vector3 spawn_pos = { center.x + off.x, center.y, center.z + off.z };
        const float eps = 0.05f;
        spawn_pos.y += (float)population_[i].genes[0].extents.y + eps; // root над полом


        int startM = (int)world_.muscles_.size();

        startPositions_.push_back(spawn_pos);
        instances_.push_back(CreatureBuilder::build(population_[i], world_, spawn_pos, context_));

        int endM = (int)world_.muscles_.size();
        muscleRanges_[i] = { startM, endM - startM };

        brains_[i].importDna(population_[i].brainDna);
        brains_[i].resetState();
    }
}

void GeneticEvolution::simulateOneGeneration() {
    elapsed_ = 0.0f;
    for (float t = 0.0f; t < GaConst::GENERATION_TIME; t += GaConst::DT) {
        elapsed_ = t;            // чтобы sin/cos менялись
        control(GaConst::DT);    // <-- вот это ключевое

        if (context_.physicsWorld())
            context_.physicsWorld()->update(GaConst::DT);

        world_.updatePhysicsExtras(context_, GaConst::DT);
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
                Vector3 cur   = rootObject.getRenderPosition();
                Vector3 start = startPositions_[i];

                float dx = cur.x - start.x;
                float dz = cur.z - start.z;

                // награда за любое движение по земле (вперёд/назад/влево/вправо)
                float move = std::sqrt(dx*dx + dz*dz);

                // штраф за "почти не сдвинулся"
                const float idleThreshold = 0.3f;                 // сколько надо пройти, чтобы не штрафовало
                float idlePenalty = std::max(0.0f, idleThreshold - move);


                float tiltPenalty = 0.0f;
                float spinPenalty = 0.0f;
                float jumpPenalty = 0.0f;

                if (rp3d::RigidBody* body = rootObject.body()) {
                    // наклон/переворот (1 = стоит ровно, 0/минус = завалился)
                    rp3d::Quaternion q = body->getTransform().getOrientation();
                    rp3d::Vector3 up = q * rp3d::Vector3(0,1,0);
                    float upright = std::clamp((float)up.y, -1.0f, 1.0f);
                    tiltPenalty = 1.0f - upright;

                    // сильное вращение = "колесо"
                    rp3d::Vector3 av = body->getAngularVelocity();
                    spinPenalty = (float)std::sqrt(av.x*av.x + av.y*av.y + av.z*av.z);
                }

                // прыжки/подскоки (если пол примерно на start.y)
                jumpPenalty = std::max(0.0f, cur.y - (start.y + 0.2f));

                fitnessValue =
                    move
                  - 3.0f * tiltPenalty
                  - 0.2f * spinPenalty
                  - 0.2f * jumpPenalty
                  - 10.0f * idlePenalty;

                if (fitnessValue < 0.0f) fitnessValue = 0.0f;


            }
        }

        fitness_[i] = fitnessValue;

        if (fitnessValue > bestFitness_) {
            bestFitness_ = fitnessValue;
            bestGenome_ = population_[i];
        }
    }
}

size_t GeneticEvolution::tournamentSelect() {
    size_t best = static_cast<size_t>(randInt(rng_, 0, GaConst::POPULATION_SIZE - 1));

    for (int j = 1; j < GaConst::TOURNAMENT_K; j++) {
        size_t cand = static_cast<size_t>(randInt(rng_, 0, GaConst::POPULATION_SIZE - 1));

        if (fitness_[cand] > fitness_[best])
            best = cand;
    }

    return best;
}

Genome GeneticEvolution::crossover(const Genome& parent_a, const Genome& parent_b) {
    Genome child = parent_a;

    const int n = static_cast<int>(min(parent_a.genes.size(), parent_b.genes.size()));

    for (int i = 0; i < n; i++) {
        if (randFloat(rng_, 0.0f, 1.0f) < 0.5f) {
            child.genes[i].type   = parent_b.genes[i].type;
            child.genes[i].size   = parent_b.genes[i].size;
            child.genes[i].mass   = parent_b.genes[i].mass;
            child.genes[i].offset = parent_b.genes[i].offset;
            child.genes[i].extents = parent_b.genes[i].extents;
            child.genes[i].sides   = parent_b.genes[i].sides;
        }
    }

    crossoverBrainDna(rng_, child, parent_b);
    normalizeGenome(child);
    return child;
}

void GeneticEvolution::mutate(Genome& genome) {
    for (Gene& gene : genome.genes) {
        if (randFloat(rng_, 0.0f, 1.0f) < GaConst::MUTATION_RATE) {
            if (gene.type == ShapeType::Sphere) {
                gene.size *= randFloat(rng_, GaConst::SIZE_SCALE_MIN, GaConst::SIZE_SCALE_MAX);
            } else {
                gene.extents.x *= randFloat(rng_, GaConst::SIZE_SCALE_MIN, GaConst::SIZE_SCALE_MAX);
                gene.extents.y *= randFloat(rng_, GaConst::SIZE_SCALE_MIN, GaConst::SIZE_SCALE_MAX);
                gene.extents.z *= randFloat(rng_, GaConst::SIZE_SCALE_MIN, GaConst::SIZE_SCALE_MAX);
                gene.size = 2.0f * std::max({ gene.extents.x, gene.extents.y, gene.extents.z });
            }

            gene.mass *= randFloat(rng_, GaConst::MASS_SCALE_MIN, GaConst::MASS_SCALE_MAX);

            gene.offset.x += randFloat(rng_, GaConst::OFFSET_JITTER_MIN, GaConst::OFFSET_JITTER_MAX);
            gene.offset.y += randFloat(rng_, GaConst::OFFSET_JITTER_MIN, GaConst::OFFSET_JITTER_MAX);
            gene.offset.z += randFloat(rng_, GaConst::OFFSET_JITTER_MIN, GaConst::OFFSET_JITTER_MAX);
        }

        // ---- УДАЛЕНИЕ ГЕНА (кроме ROOT=0) ----
        if (genome.genes.size() > 1 && randFloat(rng_, 0.0f, 1.0f) < GaConst::DELETE_GENE_RATE) {
            int del = randInt(rng_, 1, (int)genome.genes.size() - 1); // 1..end, root не удаляем
            genome.genes.erase(genome.genes.begin() + del);

            // поправить parent-индексы после сдвига
            for (size_t i = 1; i < genome.genes.size(); ++i) {
                int p = genome.genes[i].parent;
                if (p == del) genome.genes[i].parent = 0;   // дети удалённого -> к корню
                else if (p > del) genome.genes[i].parent = p - 1; // сдвиг индексов
            }
        }

    }

    // добавить новый ген (с теми же вероятностями и прямоугольниками)
    if (genome.genes.size() < static_cast<size_t>(GaConst::MAX_GENES)) {
        if (randFloat(rng_, 0.0f, 1.0f) < GaConst::MUTATION_RATE) {
            Gene new_gene{};
            new_gene.type = (randFloat(rng_, 0.0f, 1.0f) < GaConst::SPHERE_PROB) ? ShapeType::Sphere : ShapeType::Cube;

            new_gene.size = randFloat(rng_, GaConst::NEW_GENE_SIZE_MIN, GaConst::NEW_GENE_SIZE_MAX);
            new_gene.mass = randFloat(rng_, GaConst::NEW_GENE_MASS_MIN, GaConst::NEW_GENE_MASS_MAX);

            new_gene.parent = randInt(rng_, 0, static_cast<int>(genome.genes.size()) - 1);
            new_gene.offset = {
                randFloat(rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX),
                randFloat(rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX),
                randFloat(rng_, GaConst::NEW_GENE_OFFSET_MIN, GaConst::NEW_GENE_OFFSET_MAX)
            };

            if (new_gene.type == ShapeType::Cube) {
                new_gene.extents = randomRectExtents(rng_, new_gene.size * 0.5f);
                new_gene.size = 2.0f * std::max({ new_gene.extents.x, new_gene.extents.y, new_gene.extents.z });
            } else {
                new_gene.extents = rp3d::Vector3(new_gene.size * 0.5f, new_gene.size * 0.5f, new_gene.size * 0.5f);
            }

            new_gene.sides = rp3d::Vector3(new_gene.extents.x * 2.0f, new_gene.extents.y * 2.0f, new_gene.extents.z * 2.0f);

            genome.genes.push_back(new_gene);
        }
    }

    mutateBrainDna(rng_, genome, GaConst::MUTATION_RATE);
    normalizeGenome(genome);
    genome.muscles.clear();
    for (int i = 1; i < (int)genome.genes.size(); ++i) {
        genome.muscles.push_back({ genome.genes[i].parent, i });
    }
}

void GeneticEvolution::normalizeGenome(Genome& genome) {
    if (genome.genes.empty())
        return;

    genome.genes[GaConst::ROOT_GENE_INDEX].parent = GaConst::INVALID_PARENT;
    genome.genes[GaConst::ROOT_GENE_INDEX].offset = { 0, 0, 0 };

    for (size_t i = 0; i < genome.genes.size(); i++) {
        Gene& gene = genome.genes[i];

        gene.mass = clamp(gene.mass, GaConst::MIN_MASS, GaConst::MAX_MASS);

        if (gene.type == ShapeType::Sphere) {
            gene.size = clamp(gene.size, GaConst::MIN_SIZE, GaConst::MAX_SIZE);
            gene.extents = rp3d::Vector3(gene.size * 0.5f, gene.size * 0.5f, gene.size * 0.5f);
        } else {
            const float minE = 0.5f * std::max(GaConst::MIN_SIZE, GaConst::MIN_BOX_SIDE);
            const float maxE = 0.5f * GaConst::MAX_SIZE;

            gene.extents.x = std::clamp((float)gene.extents.x, minE, maxE);
            gene.extents.y = std::clamp((float)gene.extents.y, minE, maxE);
            gene.extents.z = std::clamp((float)gene.extents.z, minE, maxE);

            gene.size = 2.0f * std::max({ gene.extents.x, gene.extents.y, gene.extents.z });
            gene.size = std::clamp(gene.size, std::max(GaConst::MIN_SIZE, GaConst::MIN_BOX_SIDE), GaConst::MAX_SIZE);
        }


        gene.sides = rp3d::Vector3(gene.extents.x * 2.0f, gene.extents.y * 2.0f, gene.extents.z * 2.0f);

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

void GeneticEvolution::control(float /*dt*/) {
    if (instances_.empty()) return;
    if (brains_.size() != instances_.size()) return;
    if (!world_.objectManager_) return;

    const float t = elapsed_;
    const float s = std::sin(t * 2.0f);
    const float c = std::cos(t * 2.0f);

    const auto& objects = world_.objectManager_->getObjects();

    for (int i = 0; i < (int)instances_.size(); ++i) {
        int rootIndex = instances_[i].rootIndex;
        if (rootIndex < 0 || rootIndex >= (int)objects.size()) continue;

        auto* rootObj = world_.objectManager_->getObject(rootIndex).get();
        if (!rootObj) continue;

        rp3d::RigidBody* body = rootObj->body();
        if (!body) continue;

        rp3d::Vector3 vel = body->getLinearVelocity();
        rp3d::Vector3 avel = body->getAngularVelocity();
        rp3d::Vector3 pos = body->getTransform().getPosition();

        std::vector<float> in(NnConst::SENSOR_INPUT_COUNT, 0.0f);
        in[0] = 1.0f;
        in[1] = std::clamp((float)vel.x * 0.1f, -3.0f, 3.0f);
        in[2] = std::clamp((float)vel.z * 0.1f, -3.0f, 3.0f);
        in[3] = std::clamp((float)avel.y * 0.1f, -3.0f, 3.0f);
        in[4] = std::clamp((float)pos.y * 0.2f, -3.0f, 3.0f);
        in[5] = s;
        in[6] = c;
        in[7] = 0.0f;

        std::vector<float> out = brains_[i].forward(in);

        MuscleRange r = muscleRanges_[i];
        for (int m = 0; m < r.count; ++m) {
            Muscle& mu = world_.muscles_[r.start + m];
            rp3d::HingeJoint* joint = mu.joint;
            if (!joint) continue;

            float a = out[m % NnConst::ACTUATOR_OUTPUT_COUNT]; // [-1..1]
            float target = a * 1.2f;
            float error = target - joint->getAngle();

            if (std::fabs(error) < 0.02f) {
                joint->enableMotor(false);
                continue;
            }

            float speed = std::clamp(15.0f * error, -20.0f, 20.0f);

            joint->enableMotor(true);
            joint->setMaxMotorTorque(25.0f);
            joint->setMotorSpeed(speed);
        }
    }
}
