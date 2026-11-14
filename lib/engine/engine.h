#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <functional>
#include <memory>
#include <SDL3/SDL.h>
#include "scene.h"
#include "systemRenderer.h"
#include "systemResources.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>> m_renderer;
    SDL_Event m_event;
    bool m_quit = false;

    Scene m_currentScene;
    SystemRenderer m_systemRenderer = SystemRenderer(nullptr, nullptr);
    TextureManager m_textureManager = TextureManager(nullptr);

public:
    // engine starting
    void start(Scene scene);
    void run();
    void close();

    // game loop
    void input();
    // void update();
    // void render();

    // scene functions
    void loadScene(const Scene& scene);

    // getters
    SystemRenderer& getSystemRenderer();
    TextureManager& getTextureManager();
};


#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
