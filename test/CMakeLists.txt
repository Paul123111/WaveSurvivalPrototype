include(GoogleTest)

file(GLOB_RECURSE TEST_FILES ${CMAKE_SOURCE_DIR}/lib/sparse-set/test/*.cpp)
add_executable(SparseSetTest ${TEST_FILES})
target_link_libraries(SparseSetTest PRIVATE GTest::gtest_main lib_sparse_set)

file(GLOB_RECURSE TEST_FILES ${CMAKE_SOURCE_DIR}/lib/ecs/test/*.cpp)
add_executable(EcsTest ${TEST_FILES})
target_link_libraries(EcsTest PRIVATE GTest::gtest_main lib_ecs)

file(GLOB_RECURSE TEST_FILES ${CMAKE_SOURCE_DIR}/lib/engine/test/*.cpp)
add_executable(EngineTest ${TEST_FILES})
target_link_libraries(EngineTest PRIVATE GTest::gtest_main lib_engine)

# dlls
if(WIN32)
    foreach(tgt SparseSetTest EcsTest EngineTest)
        add_custom_command(TARGET ${tgt} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:${tgt}>
                $<TARGET_FILE_DIR:${tgt}>
                COMMAND_EXPAND_LISTS
        )
    endforeach()
endif()

# add resources dir
add_custom_target(CopyResourcesTest ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/res"
        "${PROJECT_BINARY_DIR}/test/res"
)

gtest_discover_tests(SparseSetTest)
gtest_discover_tests(EcsTest)
gtest_discover_tests(EngineTest)
