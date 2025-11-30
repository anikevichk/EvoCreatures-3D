#include "gtest/gtest.h"
#include "../../constants.h"
#include <raylib.h>
#include "../../object/BoxObject.h"
#include "../../AppState.h"


class BoxTest : public ::testing::Test {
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

TEST_F(BoxTest, createObjectTest) {

    BoxObject box(app->physics(),
        app->physicsWorld(),
        BOX_HALF_EXTENTS,
        1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);

    box.createObject();
    ASSERT_NE(box.getBody(), nullptr);
    EXPECT_EQ(box.getBody()->getType(), rp3d::BodyType::DYNAMIC);
    EXPECT_EQ(box.getBody()->getNbColliders(), 1);
}
TEST_F(BoxTest, WaterPhysicsAppliesBuoyancyWhenSubmerged) {

    BoxObject box(
        app->physics(),
        app->physicsWorld(),
        BOX_HALF_EXTENTS,
        1.0f,
        rp3d::Vector3(0.0f, 0.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED
    );

    box.createObject();
    ASSERT_NE(box.getBody(), nullptr);

    auto* body = box.getBody();

    rp3d::Transform tr(rp3d::Vector3(0.0f, -1.0f, 0.0f), rp3d::Quaternion::identity());
    body->setTransform(tr);

    body->setLinearVelocity(rp3d::Vector3(0.0f, -5.0f, 0.0f));

    WaterParams wp{
        .surfaceY = 0.0f,
        .volume = BOX_VOLUME,
        .density = 1.0f,
        .dragK = 2.0f,
        .g = 9.81f
    };

    box.applyWaterPhysics(wp);

    app->physicsWorld()->update(1.0f / 60.0f);

    rp3d::Vector3 velAfter = body->getLinearVelocity();

    EXPECT_GT(velAfter.y, -5.0f);
}

TEST_F(BoxTest, WaterPhysicsNoForceWhenAboveWater) {

    BoxObject box(
        app->physics(),
        app->physicsWorld(),
        BOX_HALF_EXTENTS,
        1.0f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED
    );

    box.createObject();
    ASSERT_NE(box.getBody(), nullptr);

    auto* body = box.getBody();
    body->setLinearVelocity(rp3d::Vector3(0.0f, -5.0f, 0.0f));

    WaterParams wp{
        .surfaceY = 0.0f,
        .volume = BOX_VOLUME,
        .density = 1.0f,
        .dragK = 2.0f,
        .g = 9.81f
    };

    box.applyWaterPhysics(wp);

    rp3d::Vector3 velAfter = body->getLinearVelocity();

    EXPECT_FLOAT_EQ(velAfter.y, -5.0f);
}
