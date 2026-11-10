#ifndef WAVESURVIVALPROTOTYPE_ENGINE_H
#define WAVESURVIVALPROTOTYPE_ENGINE_H

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"
#include "ecs.h"
#include <vector>

class Engine
{
private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Event event;
    bool game_loop_running = true;
    std::vector<Entity> entities;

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
