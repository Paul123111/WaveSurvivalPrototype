#ifndef WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
#define WAVESURVIVALPROTOTYPE_MOVESYSTEM_H

#include "world/world.h"

namespace MoveSystem
{
    void move(World& world, const std::vector<ActionState>& actions, const float& dt);
    void jump(World& world, const std::vector<ActionState>& actions, const float& dt);
}


#endif //WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
