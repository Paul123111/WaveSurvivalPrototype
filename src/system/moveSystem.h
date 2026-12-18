#ifndef WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
#define WAVESURVIVALPROTOTYPE_MOVESYSTEM_H

#include <vector>
#include "system/InputManager.h"
#include "world/entityManager.h"

namespace MoveSystem
{
    void move(EntityManager& ents, const std::vector<ActionState>& actions, const float& dt);
    void jump(EntityManager& ents, const std::vector<ActionState>& actions, const float& dt);
}


#endif //WAVESURVIVALPROTOTYPE_MOVESYSTEM_H
