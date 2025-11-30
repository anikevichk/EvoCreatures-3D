cmake_minimum_required(VERSION 3.21)
project(RaylibTest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)
find_package(ReactPhysics3D REQUIRED)
find_package(glfw3 CONFIG REQUIRED)



add_executable(RaylibTest main.cpp
        AppState.cpp
        AppState.h

        CameraController.cpp
        CameraController.h

        worlds/FlatWorld.cpp
        worlds/FlatWorld.h
        worlds/TerrainWorld.cpp
        worlds/TerrainWorld.h
        worlds/WaterWorld.cpp
        worlds/WaterWorld.h
        worlds/BaseWorld.cpp
        worlds/BaseWorld.h
        worlds/WorldContext.h
        worlds/WorldManager.cpp
        worlds/WorldManager.h

        object/BaseObject.h
        object/BoxObject.cpp
        object/BoxObject.h
        object/StaticBoxObject.cpp
        object/StaticBoxObject.h
        object/SphereObject.cpp
        object/SphereObject.h
        object/BaseObject.cpp
        object/ObjectManager.cpp
        object/ObjectManager.h
        object/WaterObject.cpp
        object/WaterObject.h
)

target_include_directories(RaylibTest PRIVATE
        ai
)
target_link_libraries(RaylibTest PRIVATE
        raylib
        glfw
        ReactPhysics3D::ReactPhysics3D
)
