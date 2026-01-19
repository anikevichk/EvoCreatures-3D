#include <gtest/gtest.h>

#include "../../app/creatures/CreatureBuilder.h"
#include "../worlds/MockWorldContext.h"

TEST(CreatureBuilder, CreatesAllObjectsFromGenome) {
    MockWorld world;
    MockWorldContext ctx;

    const int parts = 6;
    Genome g = makeLinearGenome(parts);

    auto inst = CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    EXPECT_EQ(world.objectManager_->getObjects().size(), parts);
    EXPECT_EQ(inst.objectIndices.size(), parts);
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, RootIndexIsValid) {
    MockWorld world;
    MockWorldContext ctx;

    Genome g = makeLinearGenome(4);
    auto inst = CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    EXPECT_GE(inst.rootIndex, 0);
    EXPECT_LT(inst.rootIndex, static_cast<int>(inst.objectIndices.size()));
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, ObjectIndicesAreConsistent) {
    MockWorld world;
    MockWorldContext ctx;

    Genome g = makeLinearGenome(7);
    auto inst = CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    const auto& objects = world.objectManager_->getObjects();

    for (int idx : inst.objectIndices) {
        EXPECT_GE(idx, 0);
        EXPECT_LT(idx, static_cast<int>(objects.size()));
        EXPECT_NE(objects[idx].get(), nullptr);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, CorrectNumberOfJointsCreated) {
    MockWorld world;
    MockWorldContext ctx;

    const int parts = 5;
    Genome g = makeLinearGenome(parts);

    CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    EXPECT_EQ(world.joints_.size(), parts - 1);
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, MusclesMatchGenomeDefinition) {
    MockWorld world;
    MockWorldContext ctx;

    Genome g = makeLinearGenome(6);

    CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    EXPECT_EQ(world.muscles_.size(), g.muscles.size());
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, AllJointsHaveValidBodies) {
    MockWorld world;
    MockWorldContext ctx;

    Genome g = makeLinearGenome(5);
    CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    for (auto* joint : world.joints_) {
        ASSERT_NE(joint, nullptr);
        EXPECT_NE(joint->getBody1(), nullptr);
        EXPECT_NE(joint->getBody2(), nullptr);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, JointDebugIsConsistent) {
    MockWorld world;
    MockWorldContext ctx;

    Genome g = makeLinearGenome(5);
    CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );

    for (const auto& jd : world.jointDebug_) {
        EXPECT_NE(jd.body1, nullptr);
        EXPECT_NE(jd.body2, nullptr);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());
}

TEST(CreatureBuilder, MultipleBuildsAccumulateObjects) {
    MockWorld world;
    MockWorldContext ctx;

    Genome g = makeLinearGenome(4);

    CreatureBuilder::build(
        g, world, Vector3{0, 2, 0}, ctx
    );
    size_t firstCount = world.objectManager_->getObjects().size();

    CreatureBuilder::build(
        g, world, Vector3{5, 2, 0}, ctx
    );
    size_t secondCount = world.objectManager_->getObjects().size();

    EXPECT_EQ(firstCount, 4u);
    EXPECT_EQ(secondCount, 8u);
    world.objectManager_->clearObjects(ctx.physicsWorld());
}
