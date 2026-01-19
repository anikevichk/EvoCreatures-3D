cmake_minimum_required(VERSION 3.21)
project(RaylibTest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
include(CTest)

FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
        GIT_SHALLOW    TRUE
)

FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG        5.5
        GIT_SHALLOW    TRUE
)

FetchContent_Declare(reactphysics3d
        GIT_REPOSITORY https://github.com/DanielChappuis/reactphysics3d.git
        GIT_TAG        v0.10.2
        GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(googletest raylib reactphysics3d)

set(APP_SOURCES
        app/utils/AppState.cpp
        app/utils/CameraController.cc

        app/worlds/FlatWorld.cc
        app/worlds/TerrainWorld.cc
        app/worlds/WaterWorld.cc
        app/worlds/WorldManager.cc
        app/worlds/BaseWorld.cc

        app/object/BaseObject.cc
        app/object/BoxObject.cc
        app/object/StaticBoxObject.cc
        app/object/SphereObject.cc
        app/object/ObjectManager.cc
        app/object/WaterObject.cc

        app/ai/evolution/GeneticEvolution.cc
        app/ai/neuralNetwork/NeuralNetwork.cpp

        app/creatures/CreatureBuilder.cc
)

add_library(app_core STATIC ${APP_SOURCES})
target_compile_features(app_core PUBLIC cxx_std_17)

target_include_directories(app_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/app
)

target_link_libraries(app_core PUBLIC
        raylib
        reactphysics3d
)

add_executable(RaylibTest app/Main.cpp)
target_link_libraries(RaylibTest PRIVATE app_core)

if(BUILD_TESTING)
    set(TEST_SOURCES
            tests/app/CameraControllerTest.cc
            tests/app/AppStateTest.cc
            tests/worlds/WaterWorldTest.cc
            tests/worlds/TerrainWorldTest.cc
            tests/worlds/FlatWorldTest.cc
            tests/worlds/WorldManagerTest.cc
            tests/worlds/WorldTest.cc
            tests/creatures/CreatureBuilderTests.cc

            tests/objects/StaticBoxObjectTest.cc
            tests/objects/BoxObjectTest.cc
            tests/objects/BaseObjectTest.cc
            tests/objects/SphereObjectTest.cc
            tests/objects/WaterObjectTest.cc
            tests/objects/ObjectManagerTest.cc

            tests/ai/GeneticEvolutionTest.cc
            tests/ai/GeneticEvolutionTest.cc
    )

    add_executable(tests ${TEST_SOURCES})
    target_link_libraries(tests PRIVATE
            app_core
            GTest::gtest_main
            GTest::gmock
    )
    target_compile_definitions(tests PRIVATE UNIT_TEST=1)

    include(GoogleTest)
    gtest_discover_tests(tests)
endif()
