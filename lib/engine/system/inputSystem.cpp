#include "inputSystem.h"

void InputSystem::input(SDL_Event& event, std::array<bool, KeyCount>& keyPressed) {
    while( SDL_PollEvent( &event ) != 0 ) {
        if( event.type == SDL_EVENT_QUIT ) {
            keyPressed[Quit] = true;
        }
    }
}
