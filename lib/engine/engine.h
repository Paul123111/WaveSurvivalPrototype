#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "timer.h"
#include "resource/textureManager.h"
#include "resource/tilemapDataManager.h"
#include "system/InputManager.h"
#include "world/entityManager.h"
#include "world/scene.h"


class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    SDL_Event m_event = SDL_Event();
    bool m_running = true;
    Timer m_timer;
    InputManager m_input;
    EntityManager m_ents;
    TextureManager m_textures;
    TilemapDataManager m_tilemaps;
    std::vector<System> m_systems;
    void input();
    void update();
    void render();
public:
    void start();
    void run();
    void close();
    void loadScene(SceneContext& scene);
    // these are temporary, the scene management will eventually take care of these without needing to access these
    EntityManager& ents() {
        return m_ents;
    }
    TextureManager& textures() {
        return m_textures;
    }
    TilemapDataManager& tilemaps() {
        return m_tilemaps;
    }
};

#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
