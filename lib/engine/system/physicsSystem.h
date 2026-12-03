#ifndef WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#define WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#include "component/hitbox.h"
#include "component/rigidbody.h"
#include "component/transform.h"
#include "world/world.h"

struct Moveable;

namespace PhysicsSystem
{
    void physicsTick(World& world, const std::vector<ActionState>& actions, const float& dt);

    void gravity(World& world, const std::vector<ActionState>& actions, const float& dt);
    void constrain(World& world, const std::vector<ActionState>& actions, const float& dt);

    void checkHitboxCollision(Transform& t, Hitbox& h, Transform& otherT, Hitbox& otherH, Rigidbody& m);
}

#endif //WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
