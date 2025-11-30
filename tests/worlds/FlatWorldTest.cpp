#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <reactphysics3d/reactphysics3d.h>
#include "../../worlds/FlatWorld.h"
#include "../../worlds/WorldContext.h"
#include "../../constants.h"
#include "../../object/StaticBoxObject.h"
#include "../../object/BoxObject.h"
#include "../../object/SphereObject.h"
#include "../../CameraController.h"

class MockObjectManager : public ObjectManager {
public:
    MOCK_METHOD(void, create, (rp3d::PhysicsCommon& physics, rp3d::PhysicsWorld& world, rp3d::Vector3 extens, rp3d::Vector3 pos, float mass, float sizeX, float sizeY, float sizeZ, Color color), ());
    MOCK_METHOD(void, drawAll, (), ());
};

class IPhysicsWorldMock {
public:
    virtual void update(float timeStep) = 0;
    virtual void setGravity(const rp3d::Vector3& gravity) = 0;
    virtual rp3d::Vector3 getGravity() const = 0;
    virtual void testCollision(rp3d::CollisionCallback& callback) = 0;
};

class MockWorldContext : public WorldContext {
public:
    rp3d::PhysicsCommon& physics() override {
        return mockPhysicsCommon;
    }

    rp3d::PhysicsWorld*& physicsWorld() override {
        return mockPhysicsWorld;
    }

    CameraController& camera() override {
        return mockCameraController;
    }

    rp3d::PhysicsCommon mockPhysicsCommon;
    rp3d::PhysicsWorld* mockPhysicsWorld = nullptr;
    CameraController mockCameraController;
};

class MockPhysicsWorld : public IPhysicsWorldMock {
public:
    MOCK_METHOD(void, update, (float timeStep), ());
    MOCK_METHOD(void, setGravity, (const rp3d::Vector3& gravity), ());
    MOCK_METHOD(rp3d::Vector3, getGravity, (), (const));
    MOCK_METHOD(void, testCollision, (rp3d::CollisionCallback& callback), ());
};

TEST(FlatWorldTest, BuildCreatesObjects) {
    MockObjectManager mockObjectManager;
    MockWorldContext mockWorldContext;

    rp3d::PhysicsCommon mockPhysicsCommon;
    MockPhysicsWorld mockPhysicsWorldInstance;

    EXPECT_CALL(mockWorldContext, physics()).WillOnce(testing::ReturnRef(mockPhysicsCommon));
    EXPECT_CALL(mockWorldContext, physicsWorld()).WillOnce(testing::Return(&mockPhysicsWorldInstance));

    EXPECT_CALL(mockObjectManager, create(testing::_, testing::_, testing::_, testing::_, testing::_, testing::_, testing::_, testing::_, testing::_)).Times(3);

    FlatWorld flatWorld;
    flatWorld.objectManager = &mockObjectManager;
    flatWorld.build(mockWorldContext);
}

TEST(FlatWorldTest, RenderBackgroundCallsDrawAll) {
    MockObjectManager mockObjectManager;
    MockWorldContext mockWorldContext;

    EXPECT_CALL(mockObjectManager, drawAll()).Times(1);

    FlatWorld flatWorld;
    flatWorld.objectManager = &mockObjectManager;
    flatWorld.renderBackground(mockWorldContext);
}