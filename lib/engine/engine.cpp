#include "engine.h"
#include <SDL3/SDL.h>

void Engine::start(SceneContext& scene) {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    loadScene(scene);
}

void Engine::run() {
    while (!m_keyPressed[Quit]) {
        inputSystem.input(m_event, m_keyPressed);
        renderSystem.render(m_world, m_world.textures, m_renderer.get());
    }
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(SceneContext& scene) {
    for (const std::string& pathName : scene.textures) {
        m_world.textures.load(m_renderer.get(), pathName);
    }
    m_world.load(scene);
}
