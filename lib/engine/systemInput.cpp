#include "systemInput.h"

SystemInput::SystemInput(SDL_Event& event) : m_event(event) {}

void SystemInput::input() {
    while( SDL_PollEvent( &m_event ) != 0 ) {
        if( m_event.type == SDL_EVENT_QUIT ) {
            m_keyPressed[Quit] = true;
        }
    }
}
