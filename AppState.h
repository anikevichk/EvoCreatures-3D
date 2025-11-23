    #pragma once
    #include <reactphysics3d/reactphysics3d.h>
    #include "object/PhysicsObject.h"
    #include "CameraController.h"
    #include "worlds/WorldContext.h"
    #include "worlds/WorldManager.h"

    namespace rp3d = reactphysics3d;

    //Using singleton because no need in more then one app
    class  AppState : WorldContext {
        static AppState* instance ;
        AppState(const AppState&) = delete;
        AppState& operator=(const AppState&) = delete;
        AppState() : WorldContext() {};
    public:
        ~AppState() = default;


        static AppState* getInstance();
        void destroyInstance();

        rp3d::PhysicsCommon physicsCommon;
        rp3d::PhysicsWorld* world = nullptr;

         PhysicsObject box_;
         PhysicsObject sphere_;

        WorldManager worldManager;
        CameraController cameraController;

        rp3d::PhysicsCommon& physics() override { return physicsCommon; }
        rp3d::PhysicsWorld* physicsWorld() override { return world; }

        PhysicsObject& box() override { return box_; }
        PhysicsObject& sphere() override { return sphere_; }
        const PhysicsObject& box() const override { return box_; }
        const PhysicsObject& sphere() const override { return sphere_; }

        CameraController& camera() override { return cameraController; }

        void init();
        void shutdown();
        void updateWorldSelection();
        void updatePhysics(float dt);
        void renderScene();
    };


