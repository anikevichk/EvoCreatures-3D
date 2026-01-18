/*
 *Declaration of abstarct world_ interface
 *Matvii Ivashchenko
 *Katsyaryna Anikevich
 */
#pragma once
#include "Context.h"
#include "../object/ObjectManager.hpp"
#include "../creatures/Muscle.h"

class AppState;

class BaseWorld {
public:
    virtual ~BaseWorld() = default;
    BaseWorld() {objectManager_ = new ObjectManager();};


    virtual const char* getName() const = 0;
    virtual void build(Context& ctx) = 0;
    virtual void renderBackground(const Context& ctx) const = 0;
    virtual void updatePhysicsExtras(Context& ctx, float dt) {}
    void updateMuscles( float dt);


    ObjectManager *objectManager_;
    std::vector<Muscle> muscles_;
    std::vector<rp3d::Joint*> joints_;

};


