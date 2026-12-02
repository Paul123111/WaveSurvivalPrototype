#include "inputSystem.h"

// TODO action enum that is on the game side

void InputSystem::input(SDL_Event& event, BindingTable& bindings, std::vector<ActionState>& actions, bool& running) {
    for (auto& action : actions) {
        action.pressed = false;
        action.held = false;
    }
    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_EVENT_QUIT) {
            running = false;
        } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
            // keys[event.key.scancode].pressed = true;
            actions[bindings[event.key.scancode]].pressed = true;
        }
    }
    const bool* keyArray = SDL_GetKeyboardState(nullptr);
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        // keys[i].held = keyArray[i];
        // if at least one binding for an action is held
        actions[bindings[i]].held = keyArray[i] || actions[bindings[i]].held;
    }
}
