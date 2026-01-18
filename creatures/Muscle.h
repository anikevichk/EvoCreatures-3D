#pragma once
#include <reactphysics3d/reactphysics3d.h>

struct Muscle {
    rp3d::HingeJoint* joint = nullptr;
    bool contracted = false;
};
