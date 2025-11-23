#include "CameraController.h"
#include <raymath.h>

void CameraController::init(const Vector3& pos, float fovY) {
    camera.position = pos;
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = fovY;
    camera.projection = CAMERA_PERSPECTIVE;
}

void CameraController::updateRotation()  {
    float sensitivity = 0.1f;

    Vector2 mouseDelta = GetMouseDelta();

      yaw += mouseDelta.x * sensitivity;
     pitch += mouseDelta.y * sensitivity;

     pitch = Clamp( pitch, -89.0f, 89.0f);

     camera.target.x =  camera.position.x + cosf(DEG2RAD *   yaw) * cosf(DEG2RAD *  pitch);
     camera.target.y =  camera.position.y - sinf(DEG2RAD *  pitch);
     camera.target.z =  camera.position.z + sinf(DEG2RAD *   yaw) * cosf(DEG2RAD *  pitch);
}

void CameraController::updateMovement(float dt) {
    Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    Vector3 right   = Vector3Normalize(Vector3CrossProduct(forward, camera.up));

    if (IsKeyDown(KEY_W)) {
        camera.position = Vector3Add(camera.position, Vector3Scale(forward, moveSpeed * dt));
        camera.target   = Vector3Add(camera.target,   Vector3Scale(forward, moveSpeed * dt));
    }
    if (IsKeyDown(KEY_S)) {
        camera.position = Vector3Subtract(camera.position, Vector3Scale(forward, moveSpeed * dt));
        camera.target   = Vector3Subtract(camera.target,   Vector3Scale(forward, moveSpeed * dt));
    }

    if (IsKeyDown(KEY_A)) {
        camera.position = Vector3Subtract(camera.position, Vector3Scale(right, moveSpeed * dt));
        camera.target   = Vector3Subtract(camera.target,   Vector3Scale(right, moveSpeed * dt));
    }
    if (IsKeyDown(KEY_D)) {
        camera.position = Vector3Add(camera.position, Vector3Scale(right, moveSpeed * dt));
        camera.target   = Vector3Add(camera.target,   Vector3Scale(right, moveSpeed * dt));
    }
}