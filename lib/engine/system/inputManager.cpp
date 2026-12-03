#include "inputManager.h"

void InputManager::reset() {
    for (auto& action : m_actions) {
        action.pressed = false;
        action.held = false;
    }
}

void InputManager::poll(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        m_actions[m_bindings[event.key.scancode]].pressed = true;
    }
}

void InputManager::keyboardState() {
    const bool* keyArray = SDL_GetKeyboardState(nullptr);
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        // if at least one binding for an action is held
        m_actions[m_bindings[i]].held = keyArray[i] || m_actions[m_bindings[i]].held;
    }
}

void InputManager::setBinding(SDL_Scancode scancode, int action) {
    m_bindings[scancode] = action;
    if (action >= m_actions.size()) {
        m_actions.resize(action+1, ActionState());
    }
}

std::vector<ActionState> InputManager::getActions() const {
    return m_actions;
}
