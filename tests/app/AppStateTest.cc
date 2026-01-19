#include "gtest/gtest.h"
#include "../../app/utils/AppState.h"
#include "../../app/worlds/WorldManager.h"
#include "../worlds/MockWorldContext.h"
#include <memory>

class AppStateTest : public ::testing::Test {
protected:
    AppState* appState;
    MockWorldContext ctx;
    void SetUp() override { appState = AppState::getInstance(); }
    void TearDown() override { appState->destroyInstance(); }
};

TEST_F(AppStateTest, SingletonTest) {
    AppState* appState2 = AppState::getInstance();
    EXPECT_EQ(appState, appState2);
}

TEST_F(AppStateTest, BuildAndInitCreatesPhysicsWorld) {
    appState->buildCurrentWorld();
    EXPECT_NE(appState->world_, nullptr);
    EXPECT_NO_THROW(appState->init());
}


TEST_F(AppStateTest, UpdatePhysicsWorks) {
    appState->buildCurrentWorld();
    float deltaTime = 0.016f;
    EXPECT_NO_THROW(appState->updatePhysics(deltaTime));
}

TEST_F(AppStateTest, UpdateWorldSelectionChangesWorld) {
    MockWorldContext mockContext;
    appState->buildCurrentWorld();
    BaseWorld* currentWorldBefore = &appState->worldManager_.current();

    appState->worldManager_.next(ctx);
    appState->buildCurrentWorld();
    appState->worldManager_.current().build(mockContext);

    BaseWorld* currentWorldAfter = &appState->worldManager_.current();

    EXPECT_NE(currentWorldBefore, currentWorldAfter);
}
