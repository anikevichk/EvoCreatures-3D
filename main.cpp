#include "AppState.h"

int main() {
    AppState* app = AppState::getInstance();
    app->init();

    const float dt = 1.0f / 60.0f;
    std::cout << "jajca2" << std::endl;
    while (!WindowShouldClose()) {

        app->updateWorldSelection();
        app->updatePhysics(dt);
        app->cameraController.updateMovement(dt);
        app->cameraController.updateRotation();
        app->renderScene();
    }

    app->shutdown();
    return 0;
}
