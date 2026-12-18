#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H

#include "resource/textureManager.h"
#include "resource/tilemapDataManager.h"
#include "SDL3/SDL_render.h"
#include "world/entityManager.h"

namespace Renderer
{
    void drawBackground(SDL_Renderer* renderer);
    void drawSprites(SDL_Renderer* renderer, EntityManager& ents, const TextureManager& textures);
    void drawTilemaps(SDL_Renderer* renderer, EntityManager& ents, const TextureManager& textures, const TilemapDataManager tilemaps);
    void render(SDL_Renderer* renderer);
}

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRENDERER_H
