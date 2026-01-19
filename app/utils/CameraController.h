/*
 *Declaration of camera_ control unit
 *Katsyaryna Anikevich
 */

#pragma once
#include <raylib.h>

struct CameraController {
    Camera3D camera_{};
    float yaw_ = -90.0f;
    float pitch_ = 0.0f;
    float moveSpeed_ = 10.0f;

    void init(const Vector3& pos, float fovY);
    void updateMovement(float dt);
    void updateRotation();
};
