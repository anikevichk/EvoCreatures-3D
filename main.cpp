#include "AppState.h"

int main() {
    AppState app{};
    InitApp(app);

    const float fixedTimeStep = 1.0f / 60.0f;

    while (!WindowShouldClose()) {
        UpdateWorldSelection(app);
        UpdatePhysics(app, fixedTimeStep);
        UpdateCameraMovement(app, fixedTimeStep);
        UpdateCameraRotation(app);
        RenderScene(app);
    }

    Shutdown(app);
    return 0;
}
