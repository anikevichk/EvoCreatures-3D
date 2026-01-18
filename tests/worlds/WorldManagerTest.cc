#include "MockWorldContext.h"
#include "gtest/gtest.h"
#include "../../worlds/WorldManager.h"
#include "../../worlds/FlatWorld.h"
#include "../../worlds/TerrainWorld.h"
#include "../../worlds/WaterWorld.h"

class WorldManagerTest : public ::testing::Test {
protected:
    WorldManager worldManager;
    MockWorldContext ctx;
    WorldManagerTest() {}
};

TEST_F(WorldManagerTest, ConstructorInitializesWorlds) {
    EXPECT_NE(&worldManager.current(), nullptr);
    EXPECT_TRUE(dynamic_cast<FlatWorld*>(&worldManager.current()) != nullptr);
}

TEST_F(WorldManagerTest, NextCyclesThroughWorlds) {
    worldManager.next(ctx);
    EXPECT_TRUE(dynamic_cast<TerrainWorld*>(&worldManager.current()) != nullptr);

    worldManager.next(ctx);
    EXPECT_TRUE(dynamic_cast<WaterWorld*>(&worldManager.current()) != nullptr);

    worldManager.next(ctx);
    EXPECT_TRUE(dynamic_cast<FlatWorld*>(&worldManager.current()) != nullptr);

}

TEST_F(WorldManagerTest, PrevCyclesThroughWorldsBackwards) {
    worldManager.prev(ctx);
    EXPECT_TRUE(dynamic_cast<WaterWorld*>(&worldManager.current()) != nullptr);

    worldManager.prev(ctx);
    EXPECT_TRUE(dynamic_cast<TerrainWorld*>(&worldManager.current()) != nullptr);

    worldManager.prev(ctx);
    EXPECT_TRUE(dynamic_cast<FlatWorld*>(&worldManager.current()) != nullptr);
}
