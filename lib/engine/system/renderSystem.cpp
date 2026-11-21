#include "renderSystem.h"

#include "tilemapSystem.h"
#include "../component/sprite.h"
#include "../component/transform.h"
#include "SDL3/SDL_log.h"

void RenderSystem::render(World& world, SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    auto transforms = world.entities.getAll<Transform>();
    auto sprites = world.entities.getAll<Sprite>();
    SDL_RenderClear(renderer);
    TilemapSystem::render(world, renderer);
    if (sprites != nullptr) {
        for (int id : sprites->sparseSet.getDenseSet()) {
            auto& transform = transforms->getComponent(id);
            auto& sprite = sprites->getComponent(id);
            auto* texture = world.textures.get(sprite.textureId);

            SDL_FRect srcRect;
            if (sprite.rectW > 0 && sprite.rectH > 0) {
                srcRect = {
                    sprite.rectX,
                    sprite.rectY,
                    sprite.rectW,
                    sprite.rectH
                };
            } else {
                srcRect = {
                    0.f,
                    0.f,
                    static_cast<float>(texture->w),
                    static_cast<float>(texture->h)
                };
            }

            SDL_FRect dstRect {
                transform.x,
                transform.y,
                srcRect.w,
                srcRect.h
            };

            if (!SDL_RenderTexture(renderer, texture, &srcRect, &dstRect)) {
                SDL_Log("RenderTexture failed: %s", SDL_GetError());
            }
        }
    }
    SDL_RenderPresent(renderer);
}
