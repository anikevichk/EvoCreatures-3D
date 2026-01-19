/*
Author: Matvii Ivashchenko
Description: Declares the builder function
*/
#pragma once
#include <vector>
#include <reactphysics3d/reactphysics3d.h>
#include <raylib.h>
#include "../ai/evolution/Genome.h"
#include "../worlds/BaseWorld.h"

struct CreatureInstance {
    int creatureId;
    std::vector<int> objectIndices;
    int rootIndex = -1;
};

class CreatureBuilder {
public:
    static CreatureInstance build(
        const Genome& genome,
        BaseWorld& world,
        const Vector3& position,
        Context& app
    );

    static bool hasMuscle(const Genome& genome, int parent, int child);
};
