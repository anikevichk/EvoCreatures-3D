#include "gtest/gtest.h"
#include "../../AppState.h"
#include "../../worlds/WorldManager.h"
#include "../worlds/MockWorldContext.h"
#include <memory>

class AppStateTest : public ::testing::Test {
protected:
    AppState* appState;
    void SetUp() override { appState = AppState::getInstance(); }
    void TearDown() override { appState->destroyInstance(); }
};

TEST_F(AppStateTest, SingletonTest) {
    AppState* appState2 = AppState::getInstance();
    EXPECT_EQ(appState, appState2);
}

TEST_F(AppStateTest, BuildAndInitCreatesPhysicsWorld) {
    appState->BuildCurrentWorld();
    EXPECT_NE(appState->world, nullptr);
    EXPECT_NO_THROW(appState->init());
}


TEST_F(AppStateTest, UpdatePhysicsWorks) {
    appState->BuildCurrentWorld();
    float deltaTime = 0.016f;
    EXPECT_NO_THROW(appState->updatePhysics(deltaTime));
}

TEST_F(AppStateTest, UpdateWorldSelectionChangesWorld) {
    MockWorldContext mockContext;
    appState->BuildCurrentWorld();
    BaseWorld* currentWorldBefore = &appState->worldManager.current();

    appState->worldManager.next();
    appState->BuildCurrentWorld();
    appState->worldManager.current().build(mockContext);

    BaseWorld* currentWorldAfter = &appState->worldManager.current();

    EXPECT_NE(currentWorldBefore, currentWorldAfter);
}
