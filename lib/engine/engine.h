#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "system/InputSystem.h"
#include "world/scene.h"
#include "world/world.h"

// TODO timer for frames

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;

    SDL_Event m_event = SDL_Event();
    KeyArray m_keyPressed{};

    SceneContext m_sceneContext;
    World m_world;
public:
    void start(SceneContext& scene);
    void run();
    void close();
    void loadScene(SceneContext& scene);

    // this is a bit hackish, just for testing
    World& getWorld() {
        return m_world;
    }
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
