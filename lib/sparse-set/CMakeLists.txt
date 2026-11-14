add_library(lib_sparse_set STATIC sparseSet.cpp sparseSet.h)
target_include_directories(lib_sparse_set PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(lib_sparse_set PUBLIC cxx_std_17)
