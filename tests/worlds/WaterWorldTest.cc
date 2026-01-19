#include "gtest/gtest.h"
#include "../../app/worlds/WaterWorld.h"
#include "../../app/utils/Constants.h"
#include "../../app/object/StaticBoxObject.h"
#include "../../app/object/BoxObject.h"
#include "../../app/object/WaterObject.h"
#include "MockWorldContext.h"


TEST(WaterWorldTest, TestObjectCreation) {
    WaterWorld waterWorld;
    MockWorldContext mockContext;
    waterWorld.build(mockContext);

    auto& objects = waterWorld.objectManager_->getObjects();
    ASSERT_EQ(objects.size(), 4);

    auto boxObject = dynamic_cast<BoxObject*>(objects[1].get());
    ASSERT_NE(boxObject, nullptr);
}

TEST(WaterWorldTest, TestObjectPositioning) {
    WaterWorld waterWorld;
    MockWorldContext mockContext;
    waterWorld.build(mockContext);

    auto& objects = waterWorld.objectManager_->getObjects();
    auto waterObject = dynamic_cast<WaterObject*>(objects[3].get());
    auto boxObject = dynamic_cast<BoxObject*>(objects[1].get());

    ASSERT_NE(waterObject, nullptr);
    ASSERT_NE(boxObject, nullptr);

    ASSERT_EQ(waterObject->getPosition(), rp3d::Vector3(0, WATER_CENTER_Y, 0));
    ASSERT_EQ(boxObject->getPosition(), rp3d::Vector3(0.0f, 5.0f, 0.0f));
}
