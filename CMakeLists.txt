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

add_executable(RaylibTest Main.cpp
        AppState.cpp
        AppState.h

        CameraController.cc
        CameraController.h

        worlds/FlatWorld.cc
        worlds/FlatWorld.h
        worlds/TerrainWorld.cc
        worlds/TerrainWorld.h
        worlds/WaterWorld.cc
        worlds/WaterWorld.h
        worlds/BaseWorld.h
        worlds/Context.h
        worlds/WorldManager.cc
        worlds/WorldManager.h

        object/BaseObject.h
        object/BoxObject.cc
        object/BoxObject.h
        object/StaticBoxObject.cc
        object/StaticBoxObject.h
        object/SphereObject.cc
        object/SphereObject.h
        object/BaseObject.cc
        object/ObjectManager.cc
        object/ObjectManager.hpp
        object/WaterObject.cc
        object/WaterObject.h
        ai/evolution/Genome.h
        creatures/Creature.h
        creatures/CreatureBuilder.h
        creatures/CreatureBuilder.cc
        ai/evolution/GeneticEvolutionConstants.h
        ai/evolution/GeneticEvolution.hpp
        ai/evolution/GeneticEvolution.cc
        creatures/Muscle.h
        worlds/BaseWorld.cc
        SpawnUtils.h
        ai/neuralNetwork/NeuralNetwork.cpp
        ai/neuralNetwork/NeuralNetwork.h
)


target_link_libraries(RaylibTest PRIVATE
        raylib
        ${ReactPhysics3D_LIB}
)

enable_testing()

add_executable(tests
        tests/app/CameraControllerTest.cc
        tests/app/AppStateTest.cc
        tests/worlds/WaterWorldTest.cc
        tests/worlds/TerrainWorldTest.cc
        tests/worlds/FlatWorldTest.cc
        tests/worlds/WorldManagerTest.cc
        tests/worlds/WorldTest.cc
        tests/creatures/CreatureBuilderTests.cc



        AppState.cpp
        AppState.h

        CameraController.cc
        CameraController.h

        worlds/FlatWorld.cc
        worlds/FlatWorld.h
        worlds/TerrainWorld.cc
        worlds/TerrainWorld.h
        worlds/WaterWorld.cc
        worlds/WaterWorld.h
        worlds/BaseWorld.h
        worlds/Context.h
        worlds/WorldManager.cc
        worlds/WorldManager.h

        object/BaseObject.h
        object/BoxObject.cc
        object/BoxObject.h
        object/StaticBoxObject.cc
        object/StaticBoxObject.h
        object/SphereObject.cc
        object/SphereObject.h
        object/BaseObject.cc
        object/ObjectManager.cc
        object/ObjectManager.hpp
        object/WaterObject.cc
        object/WaterObject.h
        tests/objects/StaticBoxObjectTest.cc
        tests/objects/BoxObjectTest.cc
        tests/objects/BaseObjectTest.cc
        tests/objects/SphereObjectTest.cc
        tests/objects/WaterObjectTest.cc
        tests/objects/ObjectManagerTest.cc
        ai/evolution/GeneticEvolutionConstants.h
        ai/evolution/GeneticEvolution.hpp
        ai/evolution/GeneticEvolution.cc
        SpawnUtils.h
        ai/neuralNetwork/NeuralNetwork.cpp
        ai/neuralNetwork/NeuralNetwork.h
        ai/evolution/Genome.h
        creatures/Creature.h
        creatures/CreatureBuilder.h
        creatures/CreatureBuilder.cc
        creatures/Muscle.h
        worlds/BaseWorld.cc
        tests/Ai/GeneticEvolutionTest.cc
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

