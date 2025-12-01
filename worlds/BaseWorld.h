/*
 *Declaration of abstarct world_ interface
 *Matvii Ivashchenko
 *Katsyaryna Anikevich
 */
#pragma once
#include "WorldContext.h"
#include "../object/ObjectManager.hpp"

class AppState;

class BaseWorld {
public:
    virtual ~BaseWorld() = default;
    BaseWorld() {objectManager_ = new ObjectManager();};


    virtual const char* getName() const = 0;
    virtual void build(WorldContext& ctx) = 0;
    virtual void renderBackground(const WorldContext& ctx) const = 0;
    virtual void updatePhysicsExtras(WorldContext& ctx, float dt) {}

    ObjectManager *objectManager_;
};


