#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include "CameraController.h"
#include "worlds/WorldContext.h"
#include "worlds/WorldManager.h"
    namespace rp3d = reactphysics3d;

#ifdef UNIT_TEST
    #define InitWindow(x, y, z)
    #define SetTargetFPS(x)
    #define SetMousePosition(x, y)
#endif

    //Using singleton because no need in more then one app
    class  AppState : WorldContext {
        static AppState* instance ;
        AppState(const AppState&) = delete;
        AppState& operator=(const AppState&) = delete;
    public:
        AppState() : WorldContext() {};
        ~AppState() = default;


        static AppState* getInstance();
        void destroyInstance();

        rp3d::PhysicsCommon physicsCommon;
        rp3d::PhysicsWorld* world = nullptr;


        WorldManager worldManager;
        CameraController cameraController;

        rp3d::PhysicsCommon& physics() override { return physicsCommon; }
        reactphysics3d::PhysicsWorld *&physicsWorld() override { return world; }



        CameraController& camera() override { return cameraController; }

        void init();
        void shutdown();
        void updateWorldSelection();
        void updatePhysics(float dt);
        void renderScene();
        void BuildCurrentWorld();
    };


