#include "engine.h"
#include <SDL3/SDL.h>

#include "system/physicsSystem.h"
#include "system/RenderSystem.h"
#include "system/tilemapSystem.h"

void Engine::start() {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 512, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, nullptr),
            SDL_DestroyRenderer
    );
    m_timer.init();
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
    for (auto& updateSystem : m_world.systems) {
        updateSystem(m_world, m_input.getActions(), dt);
    }
}

void Engine::render() {
    RenderSystem::render(m_world, m_renderer.get());
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(SceneContext& scene) {
    for (const std::string& pathName : scene.textures) {
        m_world.textures.load(m_renderer.get(), pathName);
    }
    m_world.systems = scene.systems;
    for (const auto& binding : scene.bindings) {
        m_input.setBinding(binding.scancode, binding.action);
    }
    m_world.load(scene);
}

