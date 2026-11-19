#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>

#include "entityManager.h"
#include "systemManager.h"
#include "system/InputSystem.h"
#include "system/RenderSystem.h"
#include "world.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    RenderSystem renderSystem; // this should become a function

    SDL_Event m_event = SDL_Event();
    std::array<bool, KeyCount> m_keyPressed{};
    InputSystem inputSystem; // this should become a function

    World m_world;
public:
    void start(const std::function<void(World&)>& createScene);
    void run();
    void close();
    void loadScene(const std::function<void(World&)>& createScene);
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
