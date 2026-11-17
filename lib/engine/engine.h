#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "systemInput.h"
#include "systemRenderer.h"
#include "world.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    SDL_Event m_event = SDL_Event();

    TextureManager m_textureManager = TextureManager(nullptr);
    SystemRenderer m_renderSystem = SystemRenderer(nullptr, nullptr);
    SystemInput m_inputSystem = SystemInput(m_event);
    World world;
public:
    Engine() {}
    void start();
    void run();
    void close();
};


#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
