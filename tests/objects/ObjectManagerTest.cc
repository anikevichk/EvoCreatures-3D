//
// Created by mivashch on 12/1/25.
//

#include "gtest/gtest.h"
#include "../../Constants.h"
#include <raylib.h>
#include "../../object/StaticBoxObject.h"
#include "../../object/BoxObject.h"
#include "../../object/SphereObject.h"
#include "../../object/WaterObject.h"
#include "../../object/ObjectManager.hpp"


#include "../../AppState.h"


class ObjectManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        extens =  rp3d::Vector3(50.0f, 50.0f, 50.0f);
        pos = rp3d::Vector3(0.0f, -1.0f, 0.0f);
        app = AppState::getInstance();
        app->init();
        objectManager = new ObjectManager();
    }

    void TearDown() override {
        delete app;
        delete objectManager;
    }

    rp3d::Vector3 extens;
    rp3d::Vector3 pos;
    AppState* app;
    ObjectManager* objectManager;

};
TEST_F(ObjectManagerTest, CreateTest) {
    objectManager->create<StaticBoxObject>(
    app->physics(),
    app->physicsWorld(),
    rp3d::Vector3(50.0f, 1.0f, 50.0f),
    rp3d::Vector3(0.0f, -4.0f, 0.0f),
    100.0f, 2.0f, 100.0f, DARKGRAY);

    ASSERT_NE(objectManager->getObject(0)->getBody(), nullptr);
    EXPECT_EQ(objectManager->getObject(0)->getBody()->getType(), rp3d::BodyType::STATIC);
    EXPECT_EQ(objectManager->getObject(0)->getBody()->getNbColliders(), 1);

    objectManager->create<BoxObject>(
        app->physics(),
        app->physicsWorld(),
        BOX_HALF_EXTENTS, 0.7f,
        rp3d::Vector3(0.0f, 5.0f, 0.0f),
        BOX_SIZE, BOX_SIZE, BOX_SIZE, RED);

    ASSERT_NE(objectManager->getObject(1)->getBody(), nullptr);
    EXPECT_EQ(objectManager->getObject(1)->getBody()->getType(), rp3d::BodyType::DYNAMIC);
    EXPECT_EQ(objectManager->getObject(1)->getBody()->getNbColliders(), 1);

    objectManager->create<SphereObject>(
        app->physics(),
        app->physicsWorld(),
        1.0f, 0.7f,
        rp3d::Vector3(3.0f, 5.0f, 0.0f),
         RED);

    ASSERT_NE(objectManager->getObject(2)->getBody(), nullptr);
    EXPECT_EQ(objectManager->getObject(2)->getBody()->getType(), rp3d::BodyType::DYNAMIC);
    EXPECT_EQ(objectManager->getObject(2)->getBody()->getNbColliders(), 1);

    objectManager->create<WaterObject>(
        app->physics(),
        app->physicsWorld(),
        rp3d::Vector3(0, WATER_CENTER_Y, 0),
        rp3d::Vector3(50, WATER_HEIGHT / 2.0f, 50),
        Color{0, 100, 255, 150});

    ASSERT_EQ(objectManager->getObject(3)->getBody(), nullptr);
    objectManager->clearObjects(app->physicsWorld());

}