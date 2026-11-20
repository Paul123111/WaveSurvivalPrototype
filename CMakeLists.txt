cmake_minimum_required(VERSION 3.31.6)
project(WaveSurvivalPrototype)
set(CMAKE_CXX_STANDARD 14)

set(SDL_SHARED ON)
set(SDL_STATIC OFF)
set(SDL_TEST OFF)

message(STATUS "-------------------------------------------------")
message(STATUS "Configuring project: ${PROJECT_NAME}")
message(STATUS "Compiler ID:         ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Building on platform: ${CMAKE_SYSTEM_NAME}")
message(STATUS "-------------------------------------------------")

# external libraries
include(FetchContent)
FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL
        GIT_TAG release-3.4.x
)
FetchContent_Declare(
        SDL3_image
        GIT_REPOSITORY https://github.com/libsdl-org/SDL_image
        GIT_TAG release-3.4.x
)
FetchContent_Declare(
        GoogleTest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
)
FetchContent_MakeAvailable(SDL3 SDL3_image GoogleTest)

# my libraries
add_subdirectory(lib/sparse-set)
add_subdirectory(lib/ecs)
add_subdirectory(lib/engine)

# tests
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(test)
endif()

# src code
add_executable(WaveSurvivalPrototype
        src/main.cpp
        src/component/moveable.h
        src/system/moveSystem.cpp
        src/system/moveSystem.h
        src/component/gravity.h
        src/system/physicsSystem.cpp
        src/system/physicsSystem.h
        src/component/jump.h
        src/component/constrain.h
        src/component/hitbox.h
        src/component/collidable.h
)
target_link_libraries(WaveSurvivalPrototype PRIVATE SDL3-shared lib_engine)

# dlls
if(WIN32)
    add_custom_command(TARGET WaveSurvivalPrototype POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:WaveSurvivalPrototype>
            $<TARGET_FILE_DIR:WaveSurvivalPrototype>
            COMMAND_EXPAND_LISTS
    )
endif()

# add resources dir
add_custom_target(CopyResources ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/res"
        "${PROJECT_BINARY_DIR}/res"
)
add_dependencies(WaveSurvivalPrototype CopyResources)