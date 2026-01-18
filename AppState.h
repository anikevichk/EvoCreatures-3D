/*
 *Declaration of main class of aplication which represents app
 * Katsyaryna Anikevich
 */

#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include "CameraController.h"
#include "worlds/Context.h"
#include "worlds/WorldManager.h"
#include <memory>
class GeneticEvolution;

namespace rp3d = reactphysics3d;

#ifdef UNIT_TEST
    #define InitWindow(x, y, z)
    #define SetTargetFPS(x)
    #define SetMousePosition(x, y)
#endif

    //Using singleton because no need in more then one app
class  AppState : Context {
        static AppState* instance ;
        AppState(const AppState&) = delete;
        AppState& operator=(const AppState&) = delete;
    public:
        AppState();
        ~AppState();

        static AppState* getInstance();
        void destroyInstance();

        rp3d::PhysicsCommon physicsCommon_;
        rp3d::PhysicsWorld* world_ = nullptr;


        WorldManager worldManager_;
        CameraController cameraController_;

        rp3d::PhysicsCommon& physics() override { return physicsCommon_; }
        reactphysics3d::PhysicsWorld *&physicsWorld() override { return world_; }

        CameraController& camera() override { return cameraController_; }

        void init();
        void shutdown();
        void updateWorldSelection();
        void updatePhysics(float dt);
        void renderScene();
        void buildCurrentWorld();

        std::unique_ptr<GeneticEvolution> ga_;

    };


