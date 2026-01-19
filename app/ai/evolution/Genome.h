/*
Author: Matvii Ivashchenko
Description: Defines the “DNA” structures for a creature (body parts, links, muscles, brain values)
*/
#pragma once
#include <vector>
#include <reactphysics3d/reactphysics3d.h>
#include "raylib.h"

enum class ShapeType {
    Cube,
    Sphere
};

struct Gene {
    ShapeType type;
    rp3d::Vector3 extents;
    rp3d::Vector3 sides;
    float size;
    float mass;
    int parent;
    Vector3 offset;
};

struct MuscleGene {
    int parent;
    int child;
};

struct Genome {
    std::vector<Gene> genes;
    std::vector<MuscleGene> muscles;
    std::vector<float> brainDna;
};

