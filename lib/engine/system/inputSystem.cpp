#include "inputSystem.h"

void InputSystem::input(SDL_Event& event, KeyArray& keys) {
    if(event.type == SDL_EVENT_QUIT) {
        keys[Quit].pressed = true;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
        case SDLK_W:
            keys[W].pressed = true;
            break;
        case SDLK_A:
            keys[A].pressed = true;
            break;
        case SDLK_S:
            keys[S].pressed = true;
            break;
        case SDLK_D:
            keys[D].pressed = true;
            break;
        default:
            break;
        }
    } else if (event.type == SDL_EVENT_KEY_UP) {
        switch (event.key.key) {
        case SDLK_W:
            keys[W].pressed = false;
            break;
        case SDLK_A:
            keys[A].pressed = false;
            break;
        case SDLK_S:
            keys[S].pressed = false;
            break;
        case SDLK_D:
            keys[D].pressed = false;
            break;
        default:
            break;
        }
    }
}
