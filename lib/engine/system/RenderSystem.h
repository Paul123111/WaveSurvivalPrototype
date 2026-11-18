#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "resourceManagers.h"
#include "../world.h"
#include "SDL3/SDL_render.h"

class RenderSystem
{
private:
    SDL_Renderer* m_renderer;
public:
    RenderSystem(SDL_Renderer* renderer);
    void render(World& world, const TextureManager& textureManager) const;

    [[nodiscard]] SDL_Renderer* getRenderer() const;
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
