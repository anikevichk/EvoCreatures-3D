#include <gtest/gtest.h>

#include "../../app/creatures/CreatureBuilder.h"
#include "../../app/ai/evolution/Genome.h"
#include "../../app/worlds/BaseWorld.h"
#include "../../app/worlds/Context.h"
#include "../../app/utils/CameraController.h"

#include <reactphysics3d/reactphysics3d.h>
#include <raylib.h>

#include <vector>
#include <cmath>
#include <memory>

namespace {

struct TestContext final : public Context {
    rp3d::PhysicsCommon pc;
    reactphysics3d::PhysicsWorld* pw = nullptr;
    CameraController cam;

    TestContext() {
        rp3d::PhysicsWorld::WorldSettings settings;
        pw = pc.createPhysicsWorld(settings);
    }

    ~TestContext() override {
        if (pw) pc.destroyPhysicsWorld(pw);
        pw = nullptr;
    }

    rp3d::PhysicsCommon& physics() override { return pc; }
    reactphysics3d::PhysicsWorld*& physicsWorld() override { return pw; }
    CameraController& camera() override { return cam; }
};

struct TestWorld final : public BaseWorld {
    const char* getName() const override { return "TestWorld"; }
    void build(Context&) override {}
    void renderBackground(const Context&) const override {}
};

static Genome oneRoot(ShapeType t) {
    Genome g;
    Gene r{};
    r.parent = -1;
    r.type = t;
    r.mass = 1.0f;
    r.size = 1.0f;
    r.extents = {0.5f, 0.5f, 0.5f};
    r.offset = {0,0,0};
    r.sides = {1,1,1};
    g.genes.push_back(r);
    return g;
}

static Genome twoNodesNoMuscle(bool cubes) {
    Genome g;

    Gene a{};
    a.parent = -1;
    a.type = cubes ? ShapeType::Cube : ShapeType::Sphere;
    a.mass = 1.0f;
    a.size = 1.0f;
    a.extents = {0.4f, 0.3f, 0.2f};
    a.offset = {0,0,0};
    a.sides = {1,1,1};
    g.genes.push_back(a);

    Gene b{};
    b.parent = 0;
    b.type = cubes ? ShapeType::Cube : ShapeType::Sphere;
    b.mass = 1.0f;
    b.size = 0.8f;
    b.extents = {0.25f, 0.25f, 0.25f};
    b.offset = {1,0,0};
    b.sides = {1,1,1};
    g.genes.push_back(b);

    return g;
}

static Genome twoNodesWithMuscle() {
    Genome g = twoNodesNoMuscle(true);
    MuscleGene m{};
    m.parent = 0;
    m.child = 1;
    g.muscles.push_back(m);
    return g;
}

static float bodyY(BaseWorld& w, int objectIndex) {
    auto* obj = w.objectManager_->getObject(objectIndex).get();
    auto* body = obj->body();
    return float(body->getTransform().getPosition().y);
}

} // namespace

TEST(CreatureBuilderTest, HasMuscleWorks) {
    Genome g = twoNodesWithMuscle();
    EXPECT_TRUE(CreatureBuilder::hasMuscle(g, 0, 1));
    EXPECT_FALSE(CreatureBuilder::hasMuscle(g, 1, 0));
    EXPECT_FALSE(CreatureBuilder::hasMuscle(g, 0, 2));
}

TEST(CreatureBuilderTest, BuildCreatesObjectsForAllGenes) {
    TestWorld world;
    TestContext ctx;

    Genome g = twoNodesNoMuscle(true);
    auto inst = CreatureBuilder::build(g, world, Vector3{0,0,0}, ctx);

    ASSERT_EQ(inst.objectIndices.size(), g.genes.size());
    ASSERT_EQ(world.objectManager_->getObjects().size(), g.genes.size());

    for (int idx : inst.objectIndices) EXPECT_GE(idx, 0);
    EXPECT_EQ(inst.objectIndices[0], inst.rootIndex);
}

TEST(CreatureBuilderTest, BuildCreatesOneJointPerNonRootGene) {
    TestWorld world;
    TestContext ctx;

    Genome g = twoNodesNoMuscle(true);
    auto inst = CreatureBuilder::build(g, world, Vector3{0,0,0}, ctx);

    EXPECT_EQ(int(world.joints_.size()), int(g.genes.size()) - 1);
}

TEST(CreatureBuilderTest, BuildCreatesMuscleForGenomeMuscleEdge) {
    TestWorld world;
    TestContext ctx;

    Genome g = twoNodesWithMuscle();
    auto inst = CreatureBuilder::build(g, world, Vector3{0,0,0}, ctx);

    EXPECT_EQ(int(world.joints_.size()), 1);
    EXPECT_EQ(int(world.muscles_.size()), 1);

    const auto& m = world.muscles_.front();
    EXPECT_NE(m.joint, nullptr);
    EXPECT_GT(m.restLength, 0.0f);
    EXPECT_GT(m.maxLength, m.minLength);
}

TEST(CreatureBuilderTest, BuildKeepsBodiesAboveGround) {
    TestWorld world;
    TestContext ctx;

    Genome g = twoNodesNoMuscle(false);
    auto inst = CreatureBuilder::build(g, world, Vector3{0,0,0}, ctx);

    for (size_t i = 0; i < g.genes.size(); ++i) {
        float y = bodyY(world, inst.objectIndices[i]);
        EXPECT_GT(y, 0.0f);
    }
}

TEST(CreatureBuilderTest, BuildOneGeneHasNoJointsNoMuscles) {
    TestWorld world;
    TestContext ctx;

    Genome g = oneRoot(ShapeType::Sphere);
    auto inst = CreatureBuilder::build(g, world, Vector3{0,0,0}, ctx);

    EXPECT_EQ(int(world.objectManager_->getObjects().size()), 1);
    EXPECT_EQ(int(world.joints_.size()), 0);
    EXPECT_EQ(int(world.muscles_.size()), 0);
    EXPECT_EQ(inst.objectIndices[0], inst.rootIndex);
}
