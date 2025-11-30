cmake_minimum_required(VERSION 3.21)
project(RaylibTest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(reactphysics3d
        GIT_REPOSITORY https://github.com/DanielChappuis/reactphysics3d.git
        GIT_TAG v0.10.2
)
FetchContent_MakeAvailable(reactphysics3d)

set(ReactPhysics3D_LIB reactphysics3d)

add_executable(RaylibTest
        main.cpp
        AppState.cpp AppState.h
        CameraController.cpp CameraController.h

        worlds/FlatWorld.cpp worlds/FlatWorld.h
        worlds/TerrainWorld.cpp worlds/TerrainWorld.h
        worlds/WaterWorld.cpp worlds/WaterWorld.h
        worlds/BaseWorld.cpp worlds/BaseWorld.h
        worlds/WorldContext.h
        worlds/WorldManager.cpp worlds/WorldManager.h

        object/BaseObject.cpp object/BaseObject.h
        object/StaticBoxObject.cpp object/StaticBoxObject.h
        object/BoxObject.cpp object/BoxObject.h
        object/SphereObject.cpp object/SphereObject.h
        object/WaterObject.cpp object/WaterObject.h
        object/ObjectManager.cpp object/ObjectManager.h
)

target_link_libraries(RaylibTest PRIVATE
        raylib
        ${ReactPhysics3D_LIB}
)

target_include_directories(RaylibTest PRIVATE
        ${raylib_SOURCE_DIR}/src
        ${glfw_SOURCE_DIR}/include
        ${reactphysics3d_SOURCE_DIR}/src
)

