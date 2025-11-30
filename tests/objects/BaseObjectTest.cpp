#include "gtest/gtest.h"
#include "../../constants.h"
#include <raylib.h>
#include "../../object/BaseObject.h"
#include "../../AppState.h"


class BaseTest : public ::testing::Test {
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

class TestObject : public BaseObject {
public:
    TestObject(rp3d::PhysicsCommon& physics,
               rp3d::PhysicsWorld* world,
               rp3d::Vector3 pos)
        : BaseObject(physics, world, pos) {}

    void createObject() override {
        rp3d::Transform tr(startPos, rp3d::Quaternion::identity());
        body = world->createRigidBody(tr);
    }
    void applyWaterPhysics(const WaterParams&) override {}
    void draw() override {}
};

TEST_F(BaseTest, ReturnsCorrectPositionWhenBodyExists)
{
    TestObject base( app->physics(),
        app->physicsWorld(),
        pos
        );
    base.createObject();   // створює body у правильній позиції

    Vector3 pos = base.getRenderPosition();

    EXPECT_FLOAT_EQ(pos.x, 0.0f);
    EXPECT_FLOAT_EQ(pos.y, -1.0f);
    EXPECT_FLOAT_EQ(pos.z, 0.0f);
}