#pragma once
#include <vector>
#include "raylib.h"

enum class ShapeType {
    Cube,
    Sphere
};

struct Gene {
    ShapeType type;
    float size;
    float mass;
    int parent;
    Vector3 offset;
    Vector3 rotation;
};

struct Genome {
    std::vector<Gene> genes;
};

