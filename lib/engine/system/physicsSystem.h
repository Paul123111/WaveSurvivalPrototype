#ifndef WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#define WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#include "component/hitbox.h"
#include "component/rigidbody.h"
#include "component/transform.h"
#include "resource/tilemapDataManager.h"
#include "world/entityManager.h"

struct Moveable;

namespace PhysicsSystem
{
    void physicsTick(EntityManager& ents, const float& dt);
    void gravity(EntityManager& ents, const float& dt);
    void constrain(EntityManager& ents);
    void checkHitboxCollision(Transform& t, Hitbox& h, Transform& otherT, Hitbox& otherH, Rigidbody& m);
    void checkTilemapCollision(EntityManager& ents, TilemapDataManager& tilemaps);
}

#endif //WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
