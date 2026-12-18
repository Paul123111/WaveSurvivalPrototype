#ifndef WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
#define WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
#include <vector>

#include "component/tilemap.h"
#include "component/transform.h"

// TODO make tilemaps be affected by transform
namespace TilemapSystem
{
    int checkTile(std::vector<int> tiles, int index);
    std::vector<int> getTilesInRadius(int index, int w, int radius);
    int positionToTileIndex(Transform& t, Tilemap& tilemap, int w);
}

#endif //WAVESURVIVALPROTOTYPE_TILEMAPSYSTEM_H
