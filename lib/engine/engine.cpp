#include "engine.h"
#include <SDL3/SDL.h>

#include "component/sprite.h"
#include "component/transform.h"

void Engine::start(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene) {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    m_systems.addSystem<TextureManager>(m_renderer.get());
    m_systems.addSystem<RenderSystem>(m_renderer.get());
    m_systems.addSystem<InputSystem>(m_event);
    loadScene(createScene);
}

void Engine::run() {
    auto* inputSystem = m_systems.getSystem<InputSystem>();
    auto* renderSystem = m_systems.getSystem<RenderSystem>();
    auto* textureSystem = m_systems.getSystem<TextureManager>();
    while (!inputSystem->keyPressed[Quit]) {
        inputSystem->input();
        renderSystem->render(m_world, *textureSystem);
    }
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene) {
    auto* textureSystem = m_systems.getSystem<TextureManager>();
    createScene(m_entityManager, *textureSystem, m_world);
}
