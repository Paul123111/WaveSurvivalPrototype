#ifndef WAVESURVIVALPROTOTYPE_ACTION_H
#define WAVESURVIVALPROTOTYPE_ACTION_H

enum class Action {
    None,
    Jump,
    MoveLeft,
    MoveRight
};

// shorthand for indexing
constexpr auto operator+(Action a) noexcept {
    return static_cast<int>(a);
}

#endif //WAVESURVIVALPROTOTYPE_ACTION_H
