#include "engine.h"
#include <SDL3/SDL.h>

void Engine::start(Scene scene) {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    m_textureManager = TextureManager(m_renderer.get());
    m_systemRenderer = SystemRenderer(m_renderer.get(), &m_textureManager);
    loadScene(scene);
}

void Engine::run() {
    while (!m_systemInput.keyPressed[Quit]) {
        m_currentScene.input(m_currentScene, *this);
        // m_currentScene.update();
        m_currentScene.render(m_currentScene, *this);
    }
}

void Engine::close() {
    SDL_Quit();
}

// TODO destroy old scene if it exists
void Engine::loadScene(const Scene& scene) {
    m_currentScene = scene;
    m_currentScene.init(m_currentScene, *this);
}

SystemRenderer& Engine::getSystemRenderer() {
    return m_systemRenderer;
}

TextureManager& Engine::getTextureManager() {
    return m_textureManager;
}

SystemInput& Engine::getSystemInput() {
    return m_systemInput;
}
