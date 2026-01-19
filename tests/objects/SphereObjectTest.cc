    #include "gtest/gtest.h"
#include "../../app/utils/Constants.h"
#include <raylib.h>
#include "../../app/utils/AppState.h"
#include "../../app/object/SphereObject.h"


class SphereTest : public ::testing::Test {
protected:
    static  AppState* app;

    static void SetUpTestSuite() {
        app = AppState::getInstance();
        app->init();
    }

    static void TearDownTestSuite() {    }

    rp3d::Vector3 pos;
};
AppState* SphereTest::app = nullptr;

TEST_F(SphereTest, createObjectTest) {

    SphereObject sphere(
        app->physics(),
        app->physicsWorld(),
        1.0f, 1.0f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f),
        BLUE);

    sphere.createObject();
    ASSERT_NE(sphere.getBody(), nullptr);
    EXPECT_EQ(sphere.getBody()->getType(), rp3d::BodyType::DYNAMIC);
    EXPECT_EQ(sphere.getBody()->getNbColliders(), 1);
}

TEST_F(SphereTest, WaterPhysicsAppliesBuoyancyWhenSubmerged) {

    SphereObject sphere(
            app->physics(),
            app->physicsWorld(),
            1.0f, 1.0f,
            rp3d::Vector3(3.0f, 5.0f, 0.0f),
            BLUE);

    sphere.createObject();
    ASSERT_NE(sphere.getBody(), nullptr);

    auto* body = sphere.getBody();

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

    sphere.applyWaterPhysics(wp);

    app->physicsWorld()->update(1.0f / 60.0f);

    rp3d::Vector3 velAfter = body->getLinearVelocity();

    EXPECT_GT(velAfter.y, -5.0f);
}

TEST_F(SphereTest, WaterPhysicsNoForceWhenAboveWater) {

    SphereObject sphere(
            app->physics(),
            app->physicsWorld(),
            1.0f, 1.0f,
            rp3d::Vector3(3.0f, 5.0f, 0.0f),
            BLUE);

    sphere.createObject();
    ASSERT_NE(sphere.getBody(), nullptr);

    auto* body = sphere.getBody();
    body->setLinearVelocity(rp3d::Vector3(0.0f, -5.0f, 0.0f));

    WaterParams wp{
        .surfaceY = 0.0f,
        .volume = BOX_VOLUME,
        .density = 1.0f,
        .dragK = 2.0f,
        .g = 9.81f
    };

    sphere.applyWaterPhysics(wp);

    rp3d::Vector3 velAfter = body->getLinearVelocity();

    EXPECT_FLOAT_EQ(velAfter.y, -5.0f);
}
