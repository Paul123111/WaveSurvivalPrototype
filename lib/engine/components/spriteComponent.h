#ifndef WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H
#define WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H

#include "SDL3/SDL_render.h"

struct SpriteComponent
{
    SDL_Texture* texture;
    int width, height = 0;
};

#endif //WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H
