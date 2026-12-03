#include "engine.h"
#include <SDL3/SDL.h>

#include "system/physicsSystem.h"
#include "system/RenderSystem.h"
#include "system/tilemapSystem.h"

void Engine::start(SceneContext& scene) {
    SDL_Init(SDL_INIT_VIDEO);
    m_window = SDL_CreateWindow("WaveSurvivalPrototype", 800, 512, 0);
    m_renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(m_window, nullptr),
            SDL_DestroyRenderer
    );
    m_timer.init();
    loadScene(scene);
}

void Engine::run() {
    while (running) {
        InputSystem::input(m_event, m_bindings, m_actions, running);
        m_timer.delta();
        PhysicsSystem::gravity(m_world, m_actions, m_timer.dt);
        PhysicsSystem::physicsTick(m_world, m_actions, m_timer.dt);
        TilemapSystem::checkTilemapCollision(m_world, m_actions, m_timer.dt);
        PhysicsSystem::constrain(m_world, m_actions, m_timer.dt);
        for (auto& updateSystem : m_world.systems) {
            updateSystem(m_world, m_actions, m_timer.dt);
        }
        RenderSystem::render(m_world, m_renderer.get());
    }
}

void Engine::close() {
    SDL_Quit();
}

void Engine::loadScene(SceneContext& scene) {
    for (const std::string& pathName : scene.textures) {
        m_world.textures.load(m_renderer.get(), pathName);
    }
    m_world.systems = scene.systems;
    m_world.load(scene);
}

void Engine::setBinding(SDL_Scancode scancode, int action) {
    m_bindings[scancode] = action;
    if (action >= m_actions.size()) {
        m_actions.resize(action+1, ActionState());
    }
}

void Timer::init() {
    last = SDL_GetPerformanceCounter();
}

void Timer::delta() {
    current = SDL_GetPerformanceCounter();
    dt = static_cast<float>(current-last) / static_cast<float>(SDL_GetPerformanceFrequency());
    if (dt > MAX_DT) {
        dt = MAX_DT;
    }
    last = current;
}
