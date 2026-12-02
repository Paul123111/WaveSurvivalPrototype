#ifndef WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
#define WAVESURVIVALPROTOTYPE_MOVESYSTEM_H

#include "world/world.h"

namespace MoveSystem
{
    void move(World& world, std::vector<ActionState>& actions, float& dt);
    void jump(World& world, std::vector<ActionState>& actions, float& dt);
}


#endif //WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
