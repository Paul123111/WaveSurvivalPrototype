#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "resourceManagers.h"
#include "../world.h"
#include "SDL3/SDL_render.h"

class RenderSystem
{
private:
    SDL_Renderer* m_renderer;
    TextureManager* m_textureManager;
public:
    RenderSystem(SDL_Renderer* renderer, TextureManager* textureManager);
    void render(World& world) const;

    [[nodiscard]] SDL_Renderer* getRenderer() const;
    [[nodiscard]] TextureManager* getTextureManager() const;
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
