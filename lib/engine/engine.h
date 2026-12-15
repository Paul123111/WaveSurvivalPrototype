#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "timer.h"
#include "system/InputManager.h"
#include "world/scene.h"
#include "world/world.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    SDL_Event m_event = SDL_Event();
    bool m_running = true;
    Timer m_timer;
    InputManager m_input;
    SceneContext m_sceneContext;
    World m_world;
    void input();
    void update();
    void render();
public:
    void start();
    void run();
    void close();
    void loadScene(SceneContext& scene);
    // this is a bit hackish, just for testing
    World& getWorld() {
        return m_world;
    }
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
