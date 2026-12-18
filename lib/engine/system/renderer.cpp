#include "Renderer.h"

#include <cmath>

#include "tilemapSystem.h"
#include "../component/sprite.h"
#include "../component/transform.h"
#include "SDL3/SDL_log.h"

void Renderer::drawBackground(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(renderer);
}

void Renderer::drawSprites(SDL_Renderer* renderer, EntityManager& ents, const TextureManager& textures) {
    const auto view = ents.view<Transform, Sprite>();
    for (int id : view) {
        auto& transform = ents.get<Transform>(id);
        auto& sprite = ents.get<Sprite>(id);
        auto* texture = textures.get(sprite.textureId);
        SDL_FRect srcRect;
        if (sprite.rectW > 0 && sprite.rectH > 0) {
            srcRect = {sprite.rectX, sprite.rectY, sprite.rectW, sprite.rectH};
        } else {
            srcRect = {0.f,0.f, static_cast<float>(texture->w), static_cast<float>(texture->h)};
        }
        SDL_FRect dstRect { transform.x, transform.y, srcRect.w, srcRect.h };
        if (!SDL_RenderTexture(renderer, texture, &srcRect, &dstRect)) {
            SDL_Log("RenderTexture failed: %s", SDL_GetError());
        }
    }
}

void Renderer::drawTilemaps(SDL_Renderer* renderer, EntityManager& ents, const TextureManager& textures, const TilemapDataManager tilemaps) {
    const auto view = ents.view<Tilemap>();
    for (int id : view) {
        auto tilemap = ents.get<Tilemap>(id);
        auto* texture = textures.get(tilemap.textureId);
        const auto& tilemapData = tilemaps.get(tilemap.tilemapDataId);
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

void Renderer::render(SDL_Renderer* renderer) {
    SDL_RenderPresent(renderer);
}
