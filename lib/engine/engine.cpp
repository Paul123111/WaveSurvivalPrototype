#include "engine.h"
#include <SDL3/SDL.h>

#include "component/spriteComponent.h"
#include "component/transformComponent.h"

void Engine::start(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene) {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    m_textureManager = TextureManager(m_renderer.get());
    m_renderSystem = RenderSystem(m_renderer.get());
    loadScene(createScene);
}

void Engine::run() {
    while (!m_inputSystem.keyPressed[Quit]) {
        m_inputSystem.input();
        m_renderSystem.render(m_world, m_textureManager);
    }
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(const std::function<void(EntityManager&, TextureManager&, World&)>& createScene) {
    createScene(m_entityManager, m_textureManager, m_world);
}
