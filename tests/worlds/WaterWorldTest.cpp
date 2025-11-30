#include "gtest/gtest.h"
#include "../../worlds/WaterWorld.h"
#include "../../constants.h"
#include <raylib.h>
#include "../../object/StaticBoxObject.h"
#include "../../object/BoxObject.h"
#include "../../object/SphereObject.h"
#include "../../object/WaterObject.h"
#include "../../CameraController.h"

class MockWorldContext : public WorldContext {
public:
    rp3d::PhysicsCommon mockPhysicsCommon;
    reactphysics3d::PhysicsWorld* mockPhysicsWorld;

    MockWorldContext() {
        mockPhysicsWorld = mockPhysicsCommon.createPhysicsWorld();
    }

    rp3d::PhysicsCommon& physics() override {
        return mockPhysicsCommon;
    }

    reactphysics3d::PhysicsWorld*& physicsWorld() override {
        return mockPhysicsWorld;
    }

    CameraController& camera() override {
        // Просто возвращаем пустой объект CameraController
        static CameraController dummyCamera;
        return dummyCamera;
    }
};


TEST(WaterWorldTest, TestObjectCreation) {
    WaterWorld waterWorld;
    MockWorldContext mockContext;
    waterWorld.build(mockContext);

    auto& objects = waterWorld.objectManager->getObjects();
    ASSERT_EQ(objects.size(), 4);

    auto boxObject = dynamic_cast<BoxObject*>(objects[1].get());
    ASSERT_NE(boxObject, nullptr);
}

TEST(WaterWorldTest, TestApplyWaterPhysics) {
    WaterWorld waterWorld;
    MockWorldContext mockContext;
    waterWorld.build(mockContext);

    // Увеличиваем плотность воды для сильного воздействия
    WaterParams wp{
        WATER_SURFACE_Y,
        BOX_VOLUME,
        100.0f,  // Увеличиваем плотность воды
        4.0f,    // Коэффициент сопротивления
        9.81f    // Гравитация
    };

    auto boxObject = dynamic_cast<BoxObject*>(waterWorld.objectManager->getObjects()[1].get());

    float initialYPosition = boxObject->getRenderPosition().y;
    std::cout << "Initial Y Position: " << initialYPosition << std::endl;

    // Применяем физику воды
    waterWorld.updatePhysicsExtras(mockContext, 0.016f);  // Один шаг обновления
    boxObject->applyWaterPhysics(wp);

    // Даем несколько шагов обновления для того, чтобы физика успела примениться
    for (int i = 0; i < 10; ++i) {
        waterWorld.updatePhysicsExtras(mockContext, 0.016f);  // Повторное обновление
    }

    float newYPosition = boxObject->getRenderPosition().y;
    std::cout << "New Y Position: " << newYPosition << std::endl;

    // Позиция должна измениться после применения физики
    ASSERT_NE(initialYPosition, newYPosition);  // Позиция должна измениться
    ASSERT_GT(newYPosition, initialYPosition);  // Ожидаем, что объект поднимется
}

