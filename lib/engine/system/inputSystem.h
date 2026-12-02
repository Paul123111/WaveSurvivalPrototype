#ifndef WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
#define WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H

#include <array>
#include <vector>

#include "SDL3/SDL_events.h"

struct ActionState
{
    bool pressed = false;
    bool held = false;
};

using BindingTable = std::array<int, SDL_SCANCODE_COUNT>; // scancodes to actions

namespace InputSystem
{
    void input(SDL_Event& event, BindingTable& bindings, std::vector<ActionState>& actions, bool& running);
}


#endif //WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
