#include "systemRenderer.h"
#include "SDL3/SDL_log.h"

SystemRenderer::SystemRenderer(SDL_Renderer* renderer, TextureManager* textureManager) {
    m_renderer = renderer;
    m_textureManager = textureManager;
}

void SystemRenderer::render(Scene& scene) const {
    SDL_SetRenderDrawColor(m_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(m_renderer);
    for (int id : scene.m_sprites.sparseSet.getDenseSet()) {
        auto& transform = scene.m_transforms.getComponent(id);
        auto& sprite = scene.m_sprites.getComponent(id);

        SDL_FRect dstRect {
            transform.x,
            transform.y,
            static_cast<float>(sprite.width),
            static_cast<float>(sprite.height)
        };

        if (!SDL_RenderTexture(m_renderer, m_textureManager->getTexture(sprite.textureId), nullptr, &dstRect)) {
            SDL_Log("RenderTexture failed: %s", SDL_GetError());
        }
    }
    SDL_RenderPresent(m_renderer);
}

SDL_Renderer* SystemRenderer::getRenderer() const {
    return m_renderer;
}

TextureManager* SystemRenderer::getTextureManager() const {
    return m_textureManager;
}
