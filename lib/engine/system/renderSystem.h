#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "../resource/textureManager.h"
#include "../world/world.h"
#include "SDL3/SDL_render.h"

class RenderSystem
{
public:
    void render(World& world, const TextureManager& textureManager, SDL_Renderer* renderer) const;
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
