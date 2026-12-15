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

class InputManager
{
private:
    std::vector<ActionState> m_actions = std::vector{ActionState()};
    std::array<int, SDL_SCANCODE_COUNT> m_bindings{};
public:
    void reset();
    void poll(SDL_Event& event);
    void keyboardState();
    void setBinding(SDL_Scancode scancode, int action); // TODO have map of string to scancodes to decouple sdl from game logic
    std::vector<ActionState> getActions() const;
};

#endif //WAVESURVIVALPROTOTYPE_INPUTMANAGER_H
