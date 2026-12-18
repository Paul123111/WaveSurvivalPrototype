add_library(lib_engine STATIC
        world/scene.h
        world/entityList.h
        engine.cpp
        engine.h
        system/renderer.cpp
        system/renderer.h
        resource/textureManager.cpp
        resource/textureManager.h
        component/sprite.h
        component/transform.h
        system/inputManager.cpp
        system/inputManager.h
        component/tilemap.h
        system/tilemapSystem.cpp
        system/tilemapSystem.h
        resource/tilemapDataManager.cpp
        resource/tilemapDataManager.h
        system/physicsSystem.cpp
        system/physicsSystem.h
        timer.cpp
        timer.h
        world/EntityManager.cpp
        world/EntityManager.h
)
target_include_directories(lib_engine PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(lib_engine PUBLIC cxx_std_17)
target_link_libraries(lib_engine PUBLIC lib_ecs SDL3-shared SDL3_image::SDL3_image lodepng)
