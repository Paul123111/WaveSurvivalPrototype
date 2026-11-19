#include "engine.h"
#include <SDL3/SDL.h>

#include "component/sprite.h"
#include "component/transform.h"

void Engine::start(const std::function<void(World&)>& createScene) {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    m_world.resources = TextureManager(m_renderer.get());
    loadScene(createScene);
}

void Engine::run() {
    auto textureSystem = m_world.resources;
    while (!m_keyPressed[Quit]) {
        inputSystem.input(m_event, m_keyPressed);
        renderSystem.render(m_world, textureSystem, m_renderer.get());
    }
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(const std::function<void(World&)>& createScene) {
    auto textureSystem = m_world.resources;
    createScene(m_world);
}
