#include "MockWorldContext.h"
#include "gtest/gtest.h"
#include "../../app/worlds/WorldManager.h"
#include "../../app/worlds/FlatWorld.h"
#include "../../app/worlds/TerrainWorld.h"
#include "../../app/worlds/WaterWorld.h"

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
