#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include <SDL3/SDL.h>
#include <ecs.h>

#include "components/spriteComponent.h"

class Engine
{
private:
    SDL_Window* m_window = nullptr;
    SDL_Renderer* m_renderer = nullptr;
    SDL_Event m_event;
    bool m_quit = false;

    const int MAX_ENTITIES = 32;
    ComponentArray<SpriteComponent> m_spriteComponents = ComponentArray<SpriteComponent>(MAX_ENTITIES);

public:
    // engine starting
    void start();
    void run();
    void close();

    // game loop
    void input();
    void update();
    void draw();
};


#endif //WAVESURVIVALPROTOTYPE_ENGINE_H
