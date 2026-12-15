#include "timer.h"

#include "SDL3/SDL_timer.h"

void Timer::init() {
    last = SDL_GetPerformanceCounter();
}

float Timer::calculateDeltaTime() {
    current = SDL_GetPerformanceCounter();
    dt = static_cast<float>(current-last) / static_cast<float>(SDL_GetPerformanceFrequency());
    if (dt > MAX_DT) {
        dt = MAX_DT;
    }
    last = current;
    return dt;
}
