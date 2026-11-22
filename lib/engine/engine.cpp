#include "engine.h"
#include <SDL3/SDL.h>
#include "system/RenderSystem.h"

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
    while (!m_keyPressed[Quit]) {
        while(SDL_PollEvent(&m_event) != 0) {
            InputSystem::input(m_event, m_keyPressed);
        }
        m_timer.delta();
        for (auto& updateSystem : m_world.systems) {
            updateSystem(m_world, m_keyPressed, m_timer.dt);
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

void Timer::init() {
    last = SDL_GetPerformanceCounter();
}

void Timer::delta() {
    current = SDL_GetPerformanceCounter();
    dt = static_cast<float>(current-last) / static_cast<float>(SDL_GetPerformanceFrequency());
    last = current;
}
