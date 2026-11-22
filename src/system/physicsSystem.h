#ifndef WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#define WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
#include "component/transform.h"
#include "world/world.h"
#include "../component/hitbox.h"
#include "../component/moveable.h"

// TODO separate out some of these functions into TilemapSystem namespace
namespace PhysicsSystem
{
    void gravity(World& world, KeyArray& keyPressed, float& dt);
    void constrain(World& world, KeyArray& keyPressed, float& dt);
    void checkTilemapCollision(World& world, KeyArray& keyPressed, float& dt);
    int checkTile(std::vector<int> tiles, int index);
    void checkHitboxCollision(Transform& t, Hitbox& h, Transform& otherT, Hitbox& otherH, Moveable& m);
    void physicsTick(World& world, KeyArray& keyPressed, float& dt);
    std::vector<int> getTilesInRadius(int index, int w, int radius);
    int positionToTileIndex(Transform& t, Tilemap& tilemap, int w);
}


#endif //WAVESURVIVALPROTOTYPE_PHYSICSSYSTEM_H
