/*
 *Implementation of camera_ control unit
 *Katsyaryna Anikevich
 */
#include "CameraController.h"
#include <raymath.h>

void CameraController::init(const Vector3& pos, float fovY) {
    camera_.position = pos;
    camera_.target = { 0.0f, 0.0f, 0.0f };
    camera_.up = { 0.0f, 1.0f, 0.0f };
    camera_.fovy = fovY;
    camera_.projection = CAMERA_PERSPECTIVE;
}

void CameraController::updateRotation()  {
    float sensitivity = 0.1f;

    Vector2 mouseDelta = GetMouseDelta();

      yaw_ += mouseDelta.x * sensitivity;
     pitch_ += mouseDelta.y * sensitivity;

     pitch_ = Clamp( pitch_, -89.0f, 89.0f);

     camera_.target.x =  camera_.position.x + cosf(DEG2RAD *   yaw_) * cosf(DEG2RAD *  pitch_);
     camera_.target.y =  camera_.position.y - sinf(DEG2RAD *  pitch_);
     camera_.target.z =  camera_.position.z + sinf(DEG2RAD *   yaw_) * cosf(DEG2RAD *  pitch_);
}

void CameraController::updateMovement(float dt) {
    Vector3 forward = Vector3Normalize(Vector3Subtract(camera_.target, camera_.position));
    Vector3 right   = Vector3Normalize(Vector3CrossProduct(forward, camera_.up));

    if (IsKeyDown(KEY_W)) {
        camera_.position = Vector3Add(camera_.position, Vector3Scale(forward, moveSpeed_ * dt));
        camera_.target   = Vector3Add(camera_.target,   Vector3Scale(forward, moveSpeed_ * dt));
    }
    if (IsKeyDown(KEY_S)) {
        camera_.position = Vector3Subtract(camera_.position, Vector3Scale(forward, moveSpeed_ * dt));
        camera_.target   = Vector3Subtract(camera_.target,   Vector3Scale(forward, moveSpeed_ * dt));
    }

    if (IsKeyDown(KEY_A)) {
        camera_.position = Vector3Subtract(camera_.position, Vector3Scale(right, moveSpeed_ * dt));
        camera_.target   = Vector3Subtract(camera_.target,   Vector3Scale(right, moveSpeed_ * dt));
    }
    if (IsKeyDown(KEY_D)) {
        camera_.position = Vector3Add(camera_.position, Vector3Scale(right, moveSpeed_ * dt));
        camera_.target   = Vector3Add(camera_.target,   Vector3Scale(right, moveSpeed_ * dt));
    }
}