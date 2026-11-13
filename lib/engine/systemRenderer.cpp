#include "systemRenderer.h"
#include "SDL3/SDL_log.h"

void SystemRenderer::render(SDL_Renderer* renderer, Scene& scene) {
    SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(renderer);
    for (int id : scene.m_sprites.sparseSet.getDenseSet()) {
        auto& transform = scene.m_transforms.getComponent(id);
        auto& sprite = scene.m_sprites.getComponent(id);

        SDL_FRect dstRect {
            transform.x,
            transform.y,
            static_cast<float>(sprite.width),
            static_cast<float>(sprite.height)
        };

        if (!SDL_RenderTexture(renderer, sprite.texture, nullptr, &dstRect)) {
            SDL_Log("RenderTexture failed: %s", SDL_GetError());
        }
    }
    SDL_RenderPresent(renderer);
}
