#include "gtest/gtest.h"
#include "../../app/worlds/FlatWorld.h"
#include "../../app/object/StaticBoxObject.h"
#include "../../app/object/BoxObject.h"
#include "../../app/object/SphereObject.h"
#include "MockWorldContext.h"


TEST(FlatWorldTest, TestObjectCreation) {
    FlatWorld flatWorld;
    MockWorldContext mockContext;
    flatWorld.build(mockContext);

    auto& objects = flatWorld.objectManager_->getObjects();

    ASSERT_EQ(objects.size(), 3);

    auto staticBoxObject = dynamic_cast<StaticBoxObject*>(objects[0].get());
    ASSERT_NE(staticBoxObject, nullptr);

    auto boxObject = dynamic_cast<BoxObject*>(objects[1].get());
    ASSERT_NE(boxObject, nullptr);

    auto sphereObject = dynamic_cast<SphereObject*>(objects[2].get());
    ASSERT_NE(sphereObject, nullptr);
}


TEST(FlatWorldTest, TestObjectPositioning) {
    FlatWorld flatWorld;
    MockWorldContext mockContext;
    flatWorld.build(mockContext);

    auto& objects = flatWorld.objectManager_->getObjects();
    auto staticBoxObject = dynamic_cast<StaticBoxObject*>(objects[0].get());
    auto boxObject = dynamic_cast<BoxObject*>(objects[1].get());
    auto sphereObject = dynamic_cast<SphereObject*>(objects[2].get());

    ASSERT_NE(staticBoxObject, nullptr);
    ASSERT_NE(boxObject, nullptr);
    ASSERT_NE(sphereObject, nullptr);

    ASSERT_FLOAT_EQ(staticBoxObject->getPosition().x, 0.0f);
    ASSERT_FLOAT_EQ(staticBoxObject->getPosition().y, -1.0f);
    ASSERT_FLOAT_EQ(staticBoxObject->getPosition().z, 0.0f);


    ASSERT_FLOAT_EQ(boxObject->getPosition().x, 0.0f);
    ASSERT_FLOAT_EQ(boxObject->getPosition().y, 5.0f);
    ASSERT_FLOAT_EQ(boxObject->getPosition().z, 0.0f);

    ASSERT_FLOAT_EQ(sphereObject->getPosition().x, 3.0f);
    ASSERT_FLOAT_EQ(sphereObject->getPosition().y, 5.0f);
    ASSERT_FLOAT_EQ(sphereObject->getPosition().z, 0.0f);
}

