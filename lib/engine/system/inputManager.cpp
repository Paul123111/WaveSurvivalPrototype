#include "inputManager.h"

#include <iostream>

void InputManager::reset() {
    for (auto& action : m_actions) {
        action.pressed = false;
        action.held = false;
    }
}

void InputManager::poll(SDL_Event& event) {
    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        m_actions[m_bindings.getBinding(event.key.scancode)].pressed = true;
    }
}

void InputManager::keyboardState() {
    const bool* keyArray = SDL_GetKeyboardState(nullptr);
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
        // if at least one binding for an action is held
        m_actions[m_bindings.getBinding(i)].held = keyArray[i] || m_actions[m_bindings.getBinding(i)].held;
    }
}

std::vector<ActionState> InputManager::getActions() const {
    return m_actions;
}

Bindings& InputManager::getBindings() {
    return m_bindings;
}

///////////////////////
// Bindings
///////////////////////
Bindings::Bindings(std::vector<ActionState>& actions) : m_actions(actions) {}

void Bindings::setBinding(std::string key, int action) {
    SDL_Scancode scancode = m_scancodeDictionary[key];
    m_bindings[scancode] = action;
    if (action >= m_actions.size()) {
        m_actions.resize(action+1, ActionState());
    }
}

int Bindings::getBinding(SDL_Scancode scancode) const {
    return m_bindings[scancode];
}

int Bindings::getBinding(int scancode) const {
    return m_bindings[scancode];
}

void Bindings::clearBindings() {
    for (auto& binding : m_bindings) {
        binding = 0;
    }
    m_actions.resize(1, ActionState());
}
