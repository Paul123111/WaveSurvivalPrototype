#file(GLOB_RECURSE SOURCE_FILES *.cpp *.h)
add_library(lib_engine STATIC engine.cpp engine.h
        system/RenderSystem.cpp
        system/RenderSystem.h
        textureSystem.cpp
        textureSystem.h
        component/sprite.h
        component/transform.h
        system/InputSystem.cpp
        system/InputSystem.h
        world.h
        entityManager.h
        systemManager.h
)
target_include_directories(lib_engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(lib_engine PUBLIC cxx_std_17)
target_link_libraries(lib_engine PUBLIC lib_ecs SDL3-shared SDL3_image::SDL3_image)
