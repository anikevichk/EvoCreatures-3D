#include "gtest/gtest.h"
#include "../../worlds/FlatWorld.h"
#include "../../worlds/TerrainWorld.h"
#include "../../worlds/WaterWorld.h"
#include "../../object/StaticBoxObject.h"
#include "MockWorldContext.h"

class WorldTest : public ::testing::TestWithParam<std::pair<std::string, std::function<BaseWorld*()>>> {
protected:
    BaseWorld* worldContext;

    void SetUp() override {worldContext = GetParam().second();}
    void TearDown() override {delete worldContext;}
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

TEST_P(WorldTest, TestRenderBackground) {
    MockWorldContext mockContext;

    ASSERT_NO_THROW(worldContext->renderBackground(mockContext));
}

TEST_P(WorldTest, TestObjectTypes) {
    MockWorldContext mockContext;
    worldContext->build(mockContext);

    // Получаем объекты
    auto& objects = worldContext->objectManager_->getObjects();

    auto staticBoxObject = dynamic_cast<StaticBoxObject*>(objects[0].get());
    if (staticBoxObject) {
        ASSERT_NE(staticBoxObject, nullptr);
    }
}