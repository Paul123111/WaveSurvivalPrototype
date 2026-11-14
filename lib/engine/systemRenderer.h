#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "scene.h"
#include "systemResources.h"
#include "SDL3/SDL_render.h"

class SystemRenderer
{
private:
    SDL_Renderer* m_renderer;
    TextureManager* m_textureManager;
public:
    SystemRenderer(SDL_Renderer* renderer, TextureManager* textureManager);
    void render(Scene& scene) const;

    [[nodiscard]] SDL_Renderer* getRenderer() const;
    [[nodiscard]] TextureManager* getTextureManager() const;
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
