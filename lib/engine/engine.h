#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "system/InputSystem.h"
#include "world/scene.h"
#include "world/world.h"

struct Timer
{
    Uint64 last = 0;
    Uint64 current = 0;
    float dt = 0.f;
    const float MAX_DT =  0.1f;
    void delta();
    void init();
};

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    bool running = true;

    SDL_Event m_event = SDL_Event();

    SceneContext m_sceneContext;
    World m_world;

    Timer m_timer;
public:
    void start(SceneContext& scene);
    void run();
    void close();
    void loadScene(SceneContext& scene);

    std::vector<ActionState> m_actions;
    BindingTable m_bindings{};

    // this is a bit hackish, just for testing
    World& getWorld() {
        return m_world;
    }
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
