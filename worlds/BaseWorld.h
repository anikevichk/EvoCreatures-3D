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

    // Debug visuals for parent-child joints (anchors + sticks)
    struct JointDebugVisual {
        rp3d::RigidBody* body1 = nullptr;
        rp3d::RigidBody* body2 = nullptr;
        rp3d::Vector3    anchorLocalBody1{0,0,0};
        rp3d::Vector3    anchorLocalBody2{0,0,0};
        bool             isMuscle = false;
    };

    void drawJointDebug() const;
    std::vector<JointDebugVisual> jointDebug_;
};


