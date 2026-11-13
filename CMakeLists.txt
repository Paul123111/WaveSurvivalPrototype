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
FetchContent_MakeAvailable(SDL3 SDL3_image)

# my libraries
#file(GLOB_RECURSE SOURCE_FILES lib/sparse-set/*.cpp lib/sparse-set/*.h)
#file(GLOB_RECURSE TEST_FILES lib/sparse-set/tests/*.cpp lib/sparse-set/tests/*.h)
#list(REMOVE_ITEM SOURCE_FILES ${TEST_FILES})
#add_library(lib_sparse_set STATIC ${SOURCE_FILES})
add_library(lib_sparse_set STATIC lib/sparse-set/sparseSet.cpp lib/sparse-set/sparseSet.h)
target_include_directories(lib_sparse_set PUBLIC "${CMAKE_SOURCE_DIR}/lib/sparse-set")

file(GLOB_RECURSE SOURCE_FILES lib/ecs/*.h)
add_library(lib_ecs INTERFACE ${SOURCE_FILES})
target_include_directories(lib_ecs INTERFACE "${CMAKE_SOURCE_DIR}/lib/ecs")
target_link_libraries(lib_ecs INTERFACE lib_sparse_set)

file(GLOB_RECURSE SOURCE_FILES lib/engine/*.cpp lib/engine/*.h)
add_library(lib_engine STATIC ${SOURCE_FILES}
        lib/engine/components/spriteComponent.cpp
        lib/engine/components/spriteComponent.h
        lib/engine/components/transformComponent.cpp
        lib/engine/components/transformComponent.h
)
target_include_directories(lib_engine PUBLIC "${CMAKE_SOURCE_DIR}/lib/engine")
target_link_libraries(lib_engine PUBLIC lib_ecs SDL3-shared SDL3_image::SDL3_image)

# src code
add_executable(WaveSurvivalPrototype
        src/main.cpp
)
target_link_libraries(WaveSurvivalPrototype PRIVATE SDL3-shared lib_engine)

# add resources dir
add_custom_target(CopyResources ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/res"
        ${PROJECT_BINARY_DIR}/res
)
add_dependencies(WaveSurvivalPrototype CopyResources)