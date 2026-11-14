add_library(lib_ecs INTERFACE ecs.h)
target_include_directories(lib_ecs INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(lib_ecs INTERFACE cxx_std_17)
target_link_libraries(lib_ecs INTERFACE lib_sparse_set)
