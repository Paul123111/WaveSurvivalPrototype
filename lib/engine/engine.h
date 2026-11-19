#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>

#include "world/scene.h"
#include "system/InputSystem.h"
#include "system/RenderSystem.h"
#include "world/world.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    RenderSystem renderSystem; // this should become a function

    SDL_Event m_event = SDL_Event();
    std::array<bool, KeyCount> m_keyPressed{};
    InputSystem inputSystem; // this should become a function

    SceneContext m_sceneContext;
    World m_world;
public:
    void start(SceneContext& scene);
    void run();
    void close();
    void loadScene(SceneContext& scene);
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
