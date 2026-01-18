/*
 *Enry point of program
 * Katsyaryna Anikevich
 */
#include "AppState.h"
#include <cstdlib>
#include <ctime>



int main() {
    AppState* app = AppState::getInstance();
    app->init();
    std::srand(static_cast<unsigned>(std::time(nullptr))); //temp

    const float dt = 1.0f / 60.0f;
    while (!WindowShouldClose()) {

        app->updateWorldSelection();
        app->updatePhysics(dt);
        app->cameraController_.updateMovement(dt);
        app->cameraController_.updateRotation();
        app->renderScene();
    }

    app->shutdown();
    return 0;
}
