#include "gtest/gtest.h"
#include "../../app/utils/Constants.h"
#include <raylib.h>
#include "../../app/object/StaticBoxObject.h"
#include "../../app/utils/AppState.h"


class StaticBoxTest : public ::testing::Test {
protected:
    void SetUp() override {
        extens =  rp3d::Vector3(50.0f, 50.0f, 50.0f);
        pos = rp3d::Vector3(0.0f, -1.0f, 0.0f);
        app = AppState::getInstance();
        app->init();
    }

    void TearDown() override {
        delete app;
    }

    rp3d::Vector3 extens;
    rp3d::Vector3 pos;
    AppState* app;
};



TEST_F(StaticBoxTest, createObjectTest) {

    StaticBoxObject box(app->physics(),
        app->physicsWorld(),
        extens,
        pos,
        100.0f, 2.0f, 100.0f, DARKGRAY);

    box.createObject();
    ASSERT_NE(box.getBody(), nullptr);
    EXPECT_EQ(box.getBody()->getType(), rp3d::BodyType::STATIC);
    EXPECT_EQ(box.getBody()->getNbColliders(), 1);
}