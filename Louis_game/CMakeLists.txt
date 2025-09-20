cmake_minimum_required(VERSION 3.10)
project(Group16_GameEngineProject)

set(CMAKE_CXX_STANDARD 17)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(main ../Louis_game/main.cpp
        ../src/physics.cpp
        ../include/entity.h
        ../src/rectentity.cpp
        ../include/structs.h
        ../src/input.cpp
        ../src/collision.cpp
        ../src/entitymanager.cpp
        ../src/engine.cpp)

target_link_libraries(main PRIVATE SDL3_image::SDL3_image SDL3::SDL3)
