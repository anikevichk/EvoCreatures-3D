/*
 *Declaration of interface to communication between app and world_
 *Matvii Ivashchenko
 *Katsyaryna Anikevich
 */
#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include "../evolution/EvolutionManager.h"

class PhysicsWorld;
class PhysicsCommon;
class PhysicsObject;
class CameraController;

class  Context {
    public:
    virtual rp3d::PhysicsCommon& physics() = 0;
    virtual reactphysics3d::PhysicsWorld *&physicsWorld() = 0;
    virtual  CameraController& camera() = 0;

    virtual ~Context(){};
    EvolutionManager evolution_;

};
