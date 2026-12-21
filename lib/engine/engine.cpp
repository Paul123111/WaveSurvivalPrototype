#include "engine.h"

#include <memory>
#include <SDL3/SDL.h>
#include "system/physics.h"
#include "system/renderer.h"

void Engine::start() {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 512, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
    SDL_CreateRenderer(m_window, nullptr),
    SDL_DestroyRenderer
    );
    m_timer.init();
    m_textures.setRenderer(m_renderer.get());
}

void Engine::run() {
    while (m_running) {
        input();
        update();
        render();
    }
}

void Engine::input() {
    m_input.reset();
    while(SDL_PollEvent(&m_event)) {
        if(m_event.type == SDL_EVENT_QUIT) {
            m_running = false;
        }
        m_input.poll(m_event);
    }
    m_input.keyboardState();
}

void Engine::update() {
    const float dt = m_timer.calculateDeltaTime();
    Physics::gravity(ents, dt),
    Physics::physicsTick(ents, dt);
    Physics::checkTilemapCollision(ents, m_tilemaps);
    Physics::constrain(ents);
    for (auto& updateSystem : m_systems) {
        updateSystem(ents, m_input.getActions(), dt);
    }
}

void Engine::render() {
    Renderer::drawBackground(m_renderer.get());
    Renderer::drawTilemaps(m_renderer.get(), ents, m_textures, m_tilemaps);
    Renderer::drawSprites(m_renderer.get(), ents, m_textures);
    Renderer::render(m_renderer.get());
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(SceneContext& scene) {
    // for (const std::string& pathName : scene.textures) {
    //     m_textures.load(m_renderer.get(), pathName);
    // }
    m_systems = scene.systems;
    for (const auto& binding : scene.bindings) {
        m_input.getBindings().setBinding(binding.key, binding.action);
    }
}

