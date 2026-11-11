#include "engine.h"

void Engine::input() {
    while( SDL_PollEvent( &m_event ) != 0 ) {
        if( m_event.type == SDL_EVENT_QUIT ) {
            m_quit = true;
        }
    }
}
