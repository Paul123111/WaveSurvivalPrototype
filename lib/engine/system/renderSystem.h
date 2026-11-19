#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "textureSystem.h"
#include "../world.h"
#include "SDL3/SDL_render.h"

// TODO RenderSystem will not hold a pointer to the engine's SDL_Renderer
// it will be treated as a special exception and be called by the engine itself
// it will not be in world.systems
// same for InputSystem, as it also requires access to engine level stuff

class RenderSystem
{
public:
    void render(World& world, const TextureManager& textureManager, SDL_Renderer* renderer) const;
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
