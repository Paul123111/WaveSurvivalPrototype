#ifndef WAVESURVIVALPROTOTYPE_TIMER_H
#define WAVESURVIVALPROTOTYPE_TIMER_H
#include "SDL3/SDL_stdinc.h"

class Timer
{
private:
    Uint64 last = 0;
    Uint64 current = 0;
    float dt = 0.f;
    const float MAX_DT =  0.1f;
public:
    void init();
    float calculateDeltaTime();
};

#endif //WAVESURVIVALPROTOTYPE_TIMER_H
