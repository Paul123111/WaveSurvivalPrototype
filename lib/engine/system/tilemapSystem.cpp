#include "tilemapSystem.h"

#include <cmath>

#include "component/tilemap.h"
#include "SDL3/SDL_log.h"

void TilemapSystem::render(World& world, SDL_Renderer* renderer) {
    auto* tilemaps = world.entities.getAll<Tilemap>();
    for (int id : tilemaps->sparseSet.getDenseSet()) {
        auto tilemap = tilemaps->getComponent(id);
        auto* texture = world.textures.get(tilemap.textureId);
        auto tilemapData = world.tilemapDataManager.get(tilemap.tilemapId);

        for (int i = 0; i < tilemapData.tiles.size(); i++) {
            if (tilemapData.tiles[i] != -1) {
                SDL_FRect srcRect = {
                    tilemap.tileSize*tilemapData.tiles[i],
                    0,
                    tilemap.tileSize,
                    tilemap.tileSize
                };

                SDL_FRect dstRect {
                    (i%tilemapData.width)*tilemap.tileSize,
                    static_cast<float>(std::floor(i/tilemapData.width))*tilemap.tileSize,
                    srcRect.w,
                    srcRect.h
                };

                // TODO batch texture calls together rather than rendering each tile separately
                if (!SDL_RenderTexture(renderer, texture, &srcRect, &dstRect)) {
                    SDL_Log("RenderTexture failed: %s", SDL_GetError());
                }
            }
        }
    }
}
