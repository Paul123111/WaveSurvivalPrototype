cmake_minimum_required(VERSION 3.31.6)
project(SparseSetTest)
set(CMAKE_CXX_STANDARD 17)

# external libraries
include(FetchContent)
FetchContent_Declare(
        GoogleTest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.18.0
)
FetchContent_MakeAvailable(GoogleTest)

file(GLOB_RECURSE SOURCE_FILES ../*.cpp ../*.h)
add_library(lib_sparse_set STATIC ${SOURCE_FILES})
target_include_directories(lib_sparse_set PUBLIC "${CMAKE_SOURCE_DIR}/lib/sparse-set")
target_link_libraries(lib_sparse_set PUBLIC GTest::gtest_main)

add_executable(SparseSetTest sparseSetTest.cpp)
target_link_libraries(SparseSetTest PRIVATE GTest::gtest_main lib_sparse_set)

enable_testing()
include(GoogleTest)
gtest_discover_tests(SparseSetTest)

