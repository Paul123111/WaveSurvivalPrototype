#include <iostream>
#include <ostream>

#include "engine.h"

void Engine::draw() {
    SDL_SetRenderDrawColor(m_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
    SDL_RenderClear(m_renderer);

    for (uint32_t i = 0; i < m_spriteComponents.getNumComponents(); i++) {
        m_spriteComponents.getComponentAtIndex(i).render(m_renderer);
    }

    SDL_RenderPresent(m_renderer);
}
