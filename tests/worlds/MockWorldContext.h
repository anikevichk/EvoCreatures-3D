#pragma once
#include "../../app/worlds/Context.h"
#include "../../app/utils/CameraController.h"
#include "../../app/worlds/BaseWorld.h"
#include "../../app/object/ObjectManager.hpp"
#include "../../app/ai/evolution/Genome.h"
#include <reactphysics3d/reactphysics3d.h>

class MockWorldContext : public Context {
public:
    rp3d::PhysicsCommon mockPhysicsCommon;
    reactphysics3d::PhysicsWorld* mockPhysicsWorld;

    MockWorldContext() { mockPhysicsWorld = mockPhysicsCommon.createPhysicsWorld();}
    rp3d::PhysicsCommon& physics() override {return mockPhysicsCommon;}
    reactphysics3d::PhysicsWorld*& physicsWorld() override { return mockPhysicsWorld;}

    CameraController& camera() override {
        static CameraController dummyCamera;
        return dummyCamera;
    }
};



class MockWorld : public BaseWorld {
public:
    std::unique_ptr<ObjectManager> ownedObjectManager;

    MockWorld() {
        ownedObjectManager = std::make_unique<ObjectManager>();
        objectManager_ = ownedObjectManager.get();
    }

    void build(Context&) override {}
    void updatePhysicsExtras(Context&, float) override {}
    const char *getName() const override { return ""; }
    void renderBackground(const Context &ctx) const override{}
};


static Genome makeLinearGenome(int parts) {
    Genome g;
    g.genes.clear();
    g.muscles.clear();


    g.genes.push_back(Gene{
        ShapeType::Cube,
    {1.2f,1.3f,1.4f,},
    {2.0f,2.0f,2.0f,},
        2.0f,
        1.5f,
        -1,
        {0,0,0}
    });

    for (int i = 1; i < parts; ++i) {
        g.genes.push_back(Gene{
            ShapeType::Cube,
            {1.0f,1.0f,1.0f,},
            {1.0f,1.0f,1.0f,},
            1.0f,
            1.0f,
            i - 1,
            {1,0,0}
        });

        g.muscles.push_back({ i - 1, i });
    }

    return g;
}
