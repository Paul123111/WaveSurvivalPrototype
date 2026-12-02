#ifndef WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
#define WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H

#include <array>
#include "SDL3/SDL_events.h"

struct KeyState
{
    bool pressed = false;
    bool held = false;
};

using KeyArray = std::array<KeyState, SDL_SCANCODE_COUNT>;

namespace InputSystem
{
    void input(SDL_Event& event, KeyArray& keys, bool& running);
}


#endif //WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
