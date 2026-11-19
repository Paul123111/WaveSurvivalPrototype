#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "../resource/textureManager.h"
#include "../world/world.h"
#include "SDL3/SDL_render.h"

namespace RenderSystem
{
    void render(World& world, SDL_Renderer* renderer);
}

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
