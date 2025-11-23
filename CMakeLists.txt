cmake_minimum_required(VERSION 3.21)
project(RaylibTest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib CONFIG REQUIRED)
find_package(ReactPhysics3D REQUIRED)

add_executable(RaylibTest main.cpp
        AppState.cpp
        AppState.h
        worlds/FlatWorld.cpp
        worlds/FlatWorld.h
        object/PhysicsObject.cpp
        object/PhysicsObject.h
        worlds/TerrainWorld.cpp
        worlds/TerrainWorld.h
        worlds/WaterWorld.cpp
        worlds/WaterWorld.h
        CameraController.cpp
        CameraController.h
)

target_link_libraries(RaylibTest PRIVATE
        raylib
        ReactPhysics3D::ReactPhysics3D
)
