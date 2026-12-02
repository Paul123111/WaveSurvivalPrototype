#ifndef WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#define WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#include "component/hitbox.h"
#include "component/rigidbody.h"
#include "component/transform.h"
#include "world/world.h"

struct Moveable;

namespace PhysicsSystem
{
    void physicsTick(World& world, std::vector<ActionState>& actions, float& dt);

    void gravity(World& world, std::vector<ActionState>& actions, float& dt);
    void constrain(World& world, std::vector<ActionState>& actions, float& dt);

    void checkHitboxCollision(Transform& t, Hitbox& h, Transform& otherT, Hitbox& otherH, Rigidbody& m);
}

#endif //WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
