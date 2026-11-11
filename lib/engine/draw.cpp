#include "engine.h"

void Engine::draw() {
    SDL_SetRenderDrawColor(m_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(m_renderer);

    for (uint32_t i = 0; i < MAX_ENTITIES; i++) {
        m_spriteComponents.getComponentById(EntityId{i})->render(m_renderer);
    }

    SDL_RenderPresent(m_renderer);
}
