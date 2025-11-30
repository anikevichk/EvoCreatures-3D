//
// Created by mivashch on 11/23/25.
//
#pragma once
#include "WorldContext.h"
#include "../object/ObjectManager.h"

class AppState;

class BaseWorld {
public:
    virtual ~BaseWorld() = default;
    BaseWorld() {objectManager = new ObjectManager();};


    virtual const char* getName() const = 0;
    virtual void build(WorldContext& ctx) = 0;
    virtual void renderBackground(const WorldContext& ctx) const = 0;
    virtual void updatePhysicsExtras(WorldContext& ctx, float dt) {}

    ObjectManager *objectManager;

};


