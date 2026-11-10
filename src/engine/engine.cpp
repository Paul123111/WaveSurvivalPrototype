#include "engine.h"
#include <SDL3/SDL.h>

void Engine::start() {
    game_loop_running = true;
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("SDL3 test", 800, 480, 0);
}

void Engine::run() {
    while (game_loop_running) {
        input();
        update();
        draw();
    }
}

void Engine::close() {
    SDL_Quit();
}
