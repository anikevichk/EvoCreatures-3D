#pragma once
#include <raylib.h>

struct CameraController {
    Camera3D camera{};
    float yaw = -90.0f;
    float pitch = 0.0f;
    float moveSpeed = 10.0f;

    void init(const Vector3& pos, float fovY);
    void updateMovement(float dt);
    void updateRotation();
};
