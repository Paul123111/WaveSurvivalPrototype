#ifndef WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
#define WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
#include "SDL3/SDL_render.h"
#include "world/world.h"

namespace TilemapSystem
{
    void render(World& world, SDL_Renderer* renderer);
}

#endif //WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
