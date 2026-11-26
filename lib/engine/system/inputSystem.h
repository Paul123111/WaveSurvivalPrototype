#ifndef WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
#define WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H

#include <array>
#include "SDL3/SDL_events.h"

enum Key
{
    W, A, S, D,
    Quit,
    KeyCount
};

struct KeyState
{
    bool pressed = false;
};

using KeyArray = std::array<KeyState, KeyCount>;

namespace InputSystem
{
    void input(SDL_Event& event, KeyArray& keys);
}


#endif //WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
