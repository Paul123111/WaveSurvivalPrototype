#ifndef WAVESURVIVALPROTOTYPE_INPUTMANAGER_H
#define WAVESURVIVALPROTOTYPE_INPUTMANAGER_H

#include <array>
#include <vector>

#include "SDL3/SDL_events.h"

struct ActionState
{
    bool pressed = false;
    bool held = false;
};

using BindingTable = std::array<int, SDL_SCANCODE_COUNT>; // scancodes to actions

class InputManager
{
private:
    std::vector<ActionState> m_actions;
    BindingTable m_bindings{};
public:
    void reset();
    void poll(SDL_Event& event);
    void keyboardState();
    void setBinding(SDL_Scancode scancode, int action);
    std::vector<ActionState> getActions() const;
};

#endif //WAVESURVIVALPROTOTYPE_INPUTMANAGER_H
