#include "engine.h"
#include <SDL3/SDL.h>

#include "components/spriteComponent.h"
#include "components/transformComponent.h"

void Engine::start() {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 480, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, NULL),
            SDL_DestroyRenderer
    );
    m_textureManager = TextureManager(m_renderer.get());
    m_renderSystem = SystemRenderer(m_renderer.get(), &m_textureManager);

    world.emplace<Transform>(0, 100.f, 150.f);
    int textureId = m_textureManager.loadTextureFromFile("PrototypeTiles.png");
    auto texture = m_textureManager.getTexture(textureId);
    world.emplace<Sprite>(0, textureId, texture->w, texture->h);

    world.emplace<Transform>(1, -64.f, 64.f);
    world.emplace<Sprite>(1, textureId, texture->w, texture->h);

    world.emplace<Transform>(2, 200.f, 250.f);
    int textureId2 = m_textureManager.loadTextureFromFile("02-potion.png");
    auto texture2 = m_textureManager.getTexture(textureId2);
    world.emplace<Sprite>(2, textureId2, texture2->w, texture2->h);
}

void Engine::run() {
    while (!m_inputSystem.keyPressed[Quit]) {
        m_inputSystem.input();
        m_renderSystem.render(world);
    }
}

void Engine::close() {
    SDL_Quit();
}
