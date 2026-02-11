cmake_minimum_required(VERSION 3.10)
project(Group16_GameEngineProject)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

add_executable(server ./src/server.cpp
        ./src/memoryallocator.cpp
        ./src/inputmanager.cpp
        ./include/event.h
        ./include/eventhandler.h
        ./src/eventmanager.cpp
        ./src/camera.cpp
        ./src/time.cpp
        ./src/physics.cpp
        ./include/entity.h
        ./src/entity.cpp
        ./src/rectentity.cpp
        ./include/structs.h
        ./src/input.cpp
        ./src/collision.cpp
        ./src/entitymanager.cpp
        ./src/engine.cpp
        ./src/threadpool.cpp)

add_executable(client ./src/client.cpp
        ./src/memoryallocator.cpp
        ./src/inputmanager.cpp
        ./include/event.h
        ./include/eventhandler.h
        ./src/eventmanager.cpp
        ./src/camera.cpp
        ./src/time.cpp
        ./src/physics.cpp
        ./include/entity.h
        ./src/entity.cpp
        ./src/rectentity.cpp
        ./include/structs.h
        ./src/input.cpp
        ./src/collision.cpp
        ./src/entitymanager.cpp
        ./src/engine.cpp
        ./src/threadpool.cpp)

find_path(CPPZMQ_INCLUDE_DIR zmq.hpp)

target_include_directories(server PRIVATE ${ZMQ_INCLUDE_DIRS})
target_include_directories(client PRIVATE ${ZMQ_INCLUDE_DIRS})

target_link_libraries(server PRIVATE SDL3_image::SDL3_image SDL3::SDL3 ${ZMQ_LIBRARIES})
target_link_libraries(client PRIVATE SDL3_image::SDL3_image SDL3::SDL3 ${ZMQ_LIBRARIES})
