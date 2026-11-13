#ifndef WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H
#define WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H

#include "systemResources.h"
#include "SDL3/SDL_render.h"

struct SpriteComponent
{
    int textureId = 0;
    int width, height = 0;
};

#endif //WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H
