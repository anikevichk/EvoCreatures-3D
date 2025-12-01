//
// Created by mivashch on 12/1/25.
//

#include "gtest/gtest.h"
#include "../../Constants.h"
#include <raylib.h>
#include "../../AppState.h"
#include "../../object/WaterObject.h"


class WaterTest : public ::testing::Test {
protected:
    void SetUp() override {
        pos = rp3d::Vector3(0.0f, -1.0f, 0.0f);
        app = AppState::getInstance();
        app->init();
    }

    void TearDown() override {
        delete app;
    }

    rp3d::Vector3 pos;
    AppState* app;
};

TEST_F(WaterTest, createObjectTest) {

    WaterObject water(
    app->physics(),
    app->physicsWorld(),
    pos,
    rp3d::Vector3(50, WATER_HEIGHT / 2.0f, 50),
    Color{0, 100, 255, 150});

    water.createObject();
    ASSERT_EQ(water.getBody(), nullptr);
}
