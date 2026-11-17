#include "systemRenderer.h"

#include "components/spriteComponent.h"
#include "components/transformComponent.h"
#include "SDL3/SDL_log.h"

SystemRenderer::SystemRenderer(SDL_Renderer* renderer, TextureManager* textureManager) {
    m_renderer = renderer;
    m_textureManager = textureManager;
}

void SystemRenderer::render(World& world) const {
    SDL_SetRenderDrawColor(m_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    auto transforms = world.getComponentVector<Transform>();
    auto sprites = world.getComponentVector<Sprite>();
    SDL_RenderClear(m_renderer);
    if (sprites != nullptr) {
        for (int id : sprites->sparseSet.getDenseSet()) {
            auto& transform = transforms->getComponent(id);
            auto& sprite = sprites->getComponent(id);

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
    }
    SDL_RenderPresent(m_renderer);
}

SDL_Renderer* SystemRenderer::getRenderer() const {
    return m_renderer;
}

TextureManager* SystemRenderer::getTextureManager() const {
    return m_textureManager;
}
