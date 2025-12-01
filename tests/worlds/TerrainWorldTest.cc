#include <climits>
#include "gtest/gtest.h"
#include "../../worlds/TerrainWorld.h"
#include "../../Constants.h"
#include "../../object/StaticBoxObject.h"
#include "../../object/BoxObject.h"
#include "../../object/SphereObject.h"
#include "MockWorldContext.h"


TEST(TerrainWorldTest, TestObjectCreation) {
    TerrainWorld terrainWorld;
    MockWorldContext mockContext;
    terrainWorld.build(mockContext);

    auto& objects = terrainWorld.objectManager_->getObjects();

    int expectedObjectsCount = (TERRAIN_SIZE_X * TERRAIN_SIZE_Z) + 3;
    ASSERT_EQ(objects.size(), expectedObjectsCount);
}

TEST(TerrainWorldTest, TestObjectPositioning) {
    TerrainWorld terrainWorld;
    MockWorldContext mockContext;
    terrainWorld.build(mockContext);

    auto& objects = terrainWorld.objectManager_->getObjects();
    auto boxObject = dynamic_cast<BoxObject*>(objects[2].get());
    auto sphereObject = dynamic_cast<SphereObject*>(objects[1].get());

    ASSERT_NE(boxObject, nullptr);
    ASSERT_NE(sphereObject, nullptr);

    ASSERT_EQ(sphereObject->getPosition(), rp3d::Vector3(3.0f, 5.0f, 0.0f));
    ASSERT_EQ(boxObject->getPosition(), rp3d::Vector3(0.0f, 5.0f, 0.0f));
}

TEST(TerrainWorldTest, TestObjectPositioningValley) {
    TerrainWorld terrainWorld;
    MockWorldContext mockContext;
    terrainWorld.build(mockContext);

    auto& objects = terrainWorld.objectManager_->getObjects();

    int gx = 11;
    int gz = 11;

    float expectedX = gx * TERRAIN_CELL_SIZE;
    float expectedZ = gz * TERRAIN_CELL_SIZE;

    int index = (gx + (TERRAIN_SIZE_X / 2)) * TERRAIN_SIZE_Z + (gz + (TERRAIN_SIZE_Z / 2)) + 3;

    float expectedY = -3.0f + 0.5f + TerrainWorld::GetTerrainHeight(gx, gz) * 0.5f;

    auto boxObject = dynamic_cast<StaticBoxObject*>(objects[index].get());
    ASSERT_NE(boxObject, nullptr);

    ASSERT_FLOAT_EQ(boxObject->getPosition().x, expectedX);
    ASSERT_FLOAT_EQ(boxObject->getPosition().y, expectedY);
    ASSERT_FLOAT_EQ(boxObject->getPosition().z, expectedZ);
}


TEST(TerrainWorldTest, TestGetTerrainHeight_ZeroCoordinates) {
    ASSERT_FLOAT_EQ(TerrainWorld::GetTerrainHeight(0, 0), 3.5f);
}

TEST(TerrainWorldTest, TestGetTerrainHeight_PositiveX) {
    float expectedHeight = std::sinf(1 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f + std::cosf(0 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f;
    ASSERT_FLOAT_EQ(TerrainWorld::GetTerrainHeight(1, 0), expectedHeight);
}

TEST(TerrainWorldTest, TestGetTerrainHeight_PositiveZ) {
    float expectedHeight = std::sinf(0 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f + std::cosf(1 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f;
    ASSERT_FLOAT_EQ(TerrainWorld::GetTerrainHeight(0, 1), expectedHeight);
}

TEST(TerrainWorldTest, TestGetTerrainHeight_EqualCoordinates) {
    float expectedHeight = std::sinf(1 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f + std::cosf(1 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f;
    ASSERT_FLOAT_EQ(TerrainWorld::GetTerrainHeight(1, 1), expectedHeight);
}

TEST(TerrainWorldTest, TestGetTerrainHeight_NegativeCoordinates) {
    float expectedHeight = std::sinf(-1 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f + std::cosf(-1 * TERRAIN_CELL_SIZE * 0.3f) * 3.5f;
    ASSERT_FLOAT_EQ(TerrainWorld::GetTerrainHeight(-1, -1), expectedHeight);
}

TEST(TerrainWorldTest, TestGetTerrainHeight_LargeIntCoordinates) {
    float expectedHeight = std::sinf(INT_MAX * TERRAIN_CELL_SIZE * 0.3f) * 3.5f + std::cosf(INT_MAX * TERRAIN_CELL_SIZE * 0.3f) * 3.5f;
    ASSERT_FLOAT_EQ(TerrainWorld::GetTerrainHeight(INT_MAX, INT_MAX), expectedHeight);
}

