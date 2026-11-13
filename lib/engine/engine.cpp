#include "engine.h"
#include <SDL3/SDL.h>

void Engine::start() {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    m_textureManager = TextureManager(m_renderer.get());
    m_systemRenderer = SystemRenderer(m_renderer.get(), &m_textureManager);
    loadScene();
}

void Engine::run() {
    while (!m_quit) {
        input();
        update();
        render();
    }
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene() {
    m_currentScene.initScene(m_textureManager);
}

void Engine::input() {
    while( SDL_PollEvent( &m_event ) != 0 ) {
        if( m_event.type == SDL_EVENT_QUIT ) {
            m_quit = true;
        }
    }
}

void Engine::update() {

}

void Engine::render() {
    m_systemRenderer.render(m_currentScene);
}
