#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>

#include "entityManager.h"
#include "system/InputSystem.h"
#include "system/RenderSystem.h"
#include "world.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    SDL_Event m_event = SDL_Event();

    TextureManager m_textureManager = TextureManager(nullptr);
    RenderSystem m_renderSystem = RenderSystem(nullptr);
    InputSystem m_inputSystem = InputSystem(m_event);
    World m_world;
    EntityManager m_entityManager;
public:
    void start(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene);
    void run();
    void close();
    void loadScene(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene);
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
