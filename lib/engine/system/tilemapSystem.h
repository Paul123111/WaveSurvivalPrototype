#ifndef WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
#define WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
#include "component/transform.h"
#include "SDL3/SDL_render.h"
#include "world/world.h"

// TODO move render to rendersystem
// TODO make tilemaps be affected by transform
namespace TilemapSystem
{
    void render(World& world, SDL_Renderer* renderer);
    int checkTile(std::vector<int> tiles, int index);
    std::vector<int> getTilesInRadius(int index, int w, int radius);
    int positionToTileIndex(Transform& t, Tilemap& tilemap, int w);
    void checkTilemapCollision(World& world, const std::vector<ActionState>& actions, const float& dt);
}

#endif //WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
