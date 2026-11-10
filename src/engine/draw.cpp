#include "engine.h"

void Engine::draw() {
    SDL_SetRenderDrawColor(renderer, 0xAA, 0x00, 0xAA, 0xFF);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}
