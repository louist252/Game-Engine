cmake_minimum_required(VERSION 3.10)
project(Louis_game)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(snake ../Louis_game/snake.cpp
        ../src/memoryallocator.cpp
        ../src/inputmanager.cpp
        ../include/event.h
        ../include/eventhandler.h
        ../src/eventmanager.cpp
        ../src/camera.cpp
        ../src/time.cpp
        ../src/physics.cpp
        ../include/entity.h
        ../src/entity.cpp
        ../src/rectentity.cpp
        ../include/structs.h
        ../src/input.cpp
        ../src/collision.cpp
        ../src/entitymanager.cpp
        ../src/engine.cpp
        ../src/threadpool.cpp
        ../include/memoryallocator.h)


find_path(CPPZMQ_INCLUDE_DIR zmq.hpp)

target_include_directories(snake PRIVATE ${ZMQ_INCLUDE_DIRS})

target_link_libraries(snake PRIVATE SDL3_image::SDL3_image SDL3::SDL3 ${ZMQ_LIBRARIES})
