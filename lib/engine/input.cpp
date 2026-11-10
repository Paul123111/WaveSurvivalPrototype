#include "engine.h"

void Engine::input() {
    while( SDL_PollEvent( &event ) != 0 ) {
        if( event.type == SDL_EVENT_QUIT ) {
            game_loop_running = false;
        }
    }
}
