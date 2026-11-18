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
    SDL_Event m_event = SDL_Event();

    World m_world;
    EntityManager m_entityManager;
    SystemManager m_systems;
public:
    void start(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene);
    void run();
    void close();
    void loadScene(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene);
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
