#include "inputSystem.h"

void InputSystem::input(SDL_Event& event, std::array<bool, KeyCount>& keyPressed) {
    if(event.type == SDL_EVENT_QUIT) {
        keyPressed[Quit] = true;
    } else if (event.type == SDL_EVENT_KEY_DOWN) {
        switch (event.key.key) {
        case SDLK_W:
            keyPressed[W] = true;
            break;
        case SDLK_A:
            keyPressed[A] = true;
            break;
        case SDLK_S:
            keyPressed[S] = true;
            break;
        case SDLK_D:
            keyPressed[D] = true;
            break;
        default:
            break;
        }
    } else if (event.type == SDL_EVENT_KEY_UP) {
        switch (event.key.key) {
        case SDLK_W:
            keyPressed[W] = false;
            break;
        case SDLK_A:
            keyPressed[A] = false;
            break;
        case SDLK_S:
            keyPressed[S] = false;
            break;
        case SDLK_D:
            keyPressed[D] = false;
            break;
        default:
            break;
        }
    }
}
