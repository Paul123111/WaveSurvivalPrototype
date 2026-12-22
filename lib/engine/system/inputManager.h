#ifndef WAVESURVIVALPROTOTYPE_INPUTMANAGER_H
#define WAVESURVIVALPROTOTYPE_INPUTMANAGER_H

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

#include "SDL3/SDL_events.h"

struct ActionState
{
    bool pressed = false;
    bool held = false;
};

class Bindings {
private:
    std::array<int, SDL_SCANCODE_COUNT> m_bindings{};
    std::vector<ActionState>& m_actions;
    std::unordered_map<std::string, SDL_Scancode> m_scancodeDictionary{
        {"up arrow", SDL_SCANCODE_UP},
        {"down arrow", SDL_SCANCODE_DOWN},
        {"left arrow", SDL_SCANCODE_LEFT},
        {"right arrow", SDL_SCANCODE_RIGHT},
        {"w", SDL_SCANCODE_W},
        {"a", SDL_SCANCODE_A},
        {"s", SDL_SCANCODE_S},
        {"d", SDL_SCANCODE_D},
        {"space", SDL_SCANCODE_SPACE},
    };
public:
    explicit Bindings(std::vector<ActionState>& actions);
    void setBinding(std::string key, int action);
    int getBinding(SDL_Scancode scancode) const;
    int getBinding(int scancode) const;
    void clearBindings();
};

class InputManager
{
private:
    std::vector<ActionState> m_actions = std::vector{ActionState()};
    Bindings m_bindings = Bindings(m_actions);
    std::unordered_map<std::string, SDL_Scancode> m_stringsToBindings = std::unordered_map<std::string, SDL_Scancode>();
public:
    void reset();
    void poll(SDL_Event& event);
    void keyboardState();
    std::vector<ActionState> getActions() const;
    Bindings& getBindings();
};

#endif //WAVESURVIVALPROTOTYPE_INPUTMANAGER_H
