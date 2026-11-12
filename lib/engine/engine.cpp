#include "engine.h"
#include <SDL3/SDL.h>

void Engine::start() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("SDL3 Test", 800, 480, 0, &m_window, &m_renderer);
    m_spriteComponents.addComponent(EntityId{0}, SpriteComponent("res/img/PrototypeTiles.png", 10, 0, m_renderer));
    m_spriteComponents.addComponent(EntityId{1}, SpriteComponent("res/img/02-potion.png", 200, 200, m_renderer));
}

void Engine::run() {
    while (!m_quit) {
        input();
        update();
        draw();
    }
}

void Engine::close() {
    SDL_Quit();
}
