#include "renderSystem.h"
#include "../component/sprite.h"
#include "../component/transform.h"
#include "SDL3/SDL_log.h"

void RenderSystem::render(World& world, const TextureManager& textureManager, SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    auto transforms = world.entities.getAll<Transform>();
    auto sprites = world.entities.getAll<Sprite>();
    SDL_RenderClear(renderer);
    if (sprites != nullptr) {
        for (int id : sprites->sparseSet.getDenseSet()) {
            auto& transform = transforms->getComponent(id);
            auto& sprite = sprites->getComponent(id);
            auto* texture = textureManager.getTexture(sprite.textureId);

            SDL_FRect dstRect {
                transform.x,
                transform.y,
                static_cast<float>(texture->w),
                static_cast<float>(texture->h)
            };

            if (!SDL_RenderTexture(renderer, texture, nullptr, &dstRect)) {
                SDL_Log("RenderTexture failed: %s", SDL_GetError());
            }
        }
    }
    SDL_RenderPresent(renderer);
}
