cmake_minimum_required(VERSION 3.21)
project(RaylibTest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY      https://github.com/google/googletest.git
        GIT_TAG main
)
FetchContent_MakeAvailable(googletest)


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
        ${ReactPhysics3D_LIB}
)

enable_testing()

add_executable(tests
        tests/app/CameraControllerTest.cpp
        tests/app/AppStateTest.cpp
        tests/worlds/WaterWorldTest.cpp
        tests/worlds/TerrainWorldTest.cpp
        tests/worlds/FlatWorldTest.cpp
        tests/worlds/WorldManagerTest.cpp
        tests/worlds/WorldTest.cpp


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
        tests/objects/StaticBoxObjectTest.cpp
        tests/objects/BoxObjectTest.cpp
        tests/objects/BaseObjectTest.cpp
        tests/objects/SphereObjectTest.cpp
        tests/objects/WaterObjectTest.cpp
        tests/objects/ObjectManagerTest.cpp
)

target_link_libraries(tests PRIVATE
        gtest_main
        gmock
        raylib
        ${ReactPhysics3D_LIB}
)

target_compile_definitions(tests PRIVATE UNIT_TEST=1)

add_test(NAME tests COMMAND tests)
add_custom_target(run_tests COMMAND ctest)

