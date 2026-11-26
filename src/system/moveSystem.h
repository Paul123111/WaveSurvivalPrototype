#ifndef WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
#define WAVESURVIVALPROTOTYPE_MOVESYSTEM_H

#include "world/world.h"

namespace MoveSystem
{
    void move(World& world, KeyArray& keys, float& dt);
    void jump(World& world, KeyArray& keys, float& dt);
}


#endif //WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
