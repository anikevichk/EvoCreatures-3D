//
// Created by mivashch on 11/23/25.
//
#pragma once
#include "WorldContext.h"

class AppState;

class BaseWorld {
public:
    virtual ~BaseWorld() = default;

    virtual const char* getName() const = 0;
    virtual void build(WorldContext& ctx) = 0;
    virtual void renderBackground(const WorldContext& ctx) const = 0;
    virtual void renderOverlay(const WorldContext& ctx) const {}
    virtual void updatePhysicsExtras(WorldContext& ctx, float dt) {}
};


