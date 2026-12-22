#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "timer.h"
#include "resource/textureManager.h"
#include "resource/tilemapManager.h"
#include "system/InputManager.h"
#include "world/entityManager.h"

using System = std::function<void(EntityManager& ents, const std::vector<ActionState>& actions, const float& dt)>;
using CreateScene = std::function<void(EntityManager& ents, Bindings& bindings, std::vector<System>& systems)>;

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    SDL_Event m_event = SDL_Event();
    bool m_running = true;
    Timer m_timer;
    InputManager m_input;
    TextureManager m_textures;
    TilemapManager m_tilemaps;
    std::vector<System> m_systems;
    EntityManager m_ents = EntityManager(m_textures, m_tilemaps);
    void input();
    void update();
    void render();
public:
    void start(const CreateScene& createScene);
    void run();
    void close();
    void clearScene();
    void loadScene(const CreateScene& createScene);
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
