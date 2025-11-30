#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <raylib.h>
#include "../../CameraController.h"

#define InitWindow InitWindowMock
#define SetTargetFPS SetTargetFPSMock
#define CloseWindow CloseWindowMock

Vector2 GetMockMouseDelta() {
    return {10.0f, 5.0f};
}

void InitWindowMock(int width, int height, const char* title) {
}

void SetTargetFPSMock(int fps) {
}

void CloseWindowMock() {
}

TEST(CameraControllerTest, InitTest) {
    CameraController controller;
    Vector3 position = {10.0f, 5.0f, 0.0f};
    float fovY = 60.0f;

    controller.init(position, fovY);

    EXPECT_EQ(controller.camera.fovy, fovY);
    EXPECT_EQ(controller.camera.position.x, position.x);
    EXPECT_EQ(controller.camera.position.y, position.y);
    EXPECT_EQ(controller.camera.position.z, position.z);
    EXPECT_EQ(controller.yaw, -90.0f);
    EXPECT_EQ(controller.pitch, 0.0f);
}

TEST(CameraControllerTest, UpdateRotationTest) {
    CameraController controller;
    Vector3 initialPosition = {10.0f, 5.0f, 0.0f};
    controller.init(initialPosition, 60.0f);

    Vector2 mockDelta = GetMockMouseDelta();

    controller.yaw += mockDelta.x * 0.1f;
    controller.pitch += mockDelta.y * 0.1f;
    controller.updateRotation();

    EXPECT_NE(controller.camera.target.x, initialPosition.x);
    EXPECT_NE(controller.camera.target.y, initialPosition.y);
    EXPECT_NE(controller.camera.target.z, initialPosition.z);
}

TEST(CameraControllerTest, PitchClampingTest) {
    CameraController controller;
    controller.init({0.0f, 0.0f, 0.0f}, 60.0f);

    controller.pitch = -100.0f;
    controller.updateRotation();
    EXPECT_EQ(controller.pitch, -89.0f);

    controller.pitch = 100.0f;
    controller.updateRotation();
    EXPECT_EQ(controller.pitch, 89.0f);
}


TEST(CameraControllerTest, CameraTargetUpdateTest) {
    CameraController controller;
    Vector3 initialPosition = {0.0f, 0.0f, 0.0f};
    controller.init(initialPosition, 60.0f);

    controller.yaw += 10.0f;
    controller.updateRotation();

    EXPECT_NE(controller.camera.target.x, initialPosition.x);
    EXPECT_NE(controller.camera.target.z, initialPosition.z);
}

