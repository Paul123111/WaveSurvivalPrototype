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

class InputSystem
{
private:
public:
    void input(SDL_Event& event, std::array<bool, KeyCount>& keyPressed);
};


#endif //WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
