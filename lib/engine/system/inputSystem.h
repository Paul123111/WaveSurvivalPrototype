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

using KeyArray = std::array<bool, KeyCount>;

namespace InputSystem
{
    void input(SDL_Event& event, KeyArray& keyPressed);
}


#endif //WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
