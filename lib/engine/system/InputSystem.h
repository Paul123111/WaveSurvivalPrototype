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
    SDL_Event& m_event;
    std::array<bool, KeyCount> m_keyPressed{};
public:
    const std::array<bool, KeyCount>& keyPressed = m_keyPressed;
    InputSystem(SDL_Event& event);
    void input();
};


#endif //WAVESURVIVALPROTOTYPE_SYSTEMINPUT_H
