#include "gtest/gtest.h"
#include "../../app/worlds/FlatWorld.h"
#include "../../app/worlds/TerrainWorld.h"
#include "../../app/worlds/WaterWorld.h"
#include "../../app/object/StaticBoxObject.h"
#include "MockWorldContext.h"

class WorldTest : public ::testing::TestWithParam<
    std::pair<std::string, std::function<BaseWorld*()>>
> {
protected:
    BaseWorld* worldContext;
    MockWorldContext mockContext;

    void SetUp() override {
        worldContext = GetParam().second();
    }

    void TearDown() override {
        if (worldContext && worldContext->objectManager_) {
            worldContext->objectManager_->clearObjects(mockContext.physicsWorld());
        }
        delete worldContext;
    }
};


INSTANTIATE_TEST_SUITE_P(
    WorldNameTests,
    WorldTest,
    ::testing::Values(
        std::make_pair(std::string("WORLD 1: FLOOR"), []() { return new FlatWorld(); }),
        std::make_pair(std::string("WORLD 2: TERRAIN"), []() { return new TerrainWorld(); }),
        std::make_pair(std::string("WORLD 3: WATER"), []() { return new WaterWorld(); })
    )
);

TEST_P(WorldTest, TestGetName) {
    const std::string& expectedName = GetParam().first;
    ASSERT_STREQ(worldContext->getName(), expectedName.c_str());
}


TEST_P(WorldTest, TestObjectTypes) {
    worldContext->build(mockContext);

    auto& objects = worldContext->objectManager_->getObjects();
    ASSERT_FALSE(objects.empty());

    auto staticBoxObject =
        dynamic_cast<StaticBoxObject*>(objects[0].get());

    ASSERT_NE(staticBoxObject, nullptr);
}
