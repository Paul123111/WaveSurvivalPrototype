#ifndef WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#define WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#include "world/world.h"

namespace PhysicsSystem
{
    void gravity(World& world, KeyArray& keyPressed, float& dt);
    void constrain(World& world, KeyArray& keyPressed, float& dt);
    void checkCollision(World& world, KeyArray& keyPressed, float& dt);
};


#endif //WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
