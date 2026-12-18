#include "tilemapSystem.h"
#include <cmath>
#include "physicsSystem.h"
#include "component/gravity.h"
#include "component/tilemap.h"
#include "SDL3/SDL_log.h"

int TilemapSystem::checkTile(std::vector<int> tiles, int index) {
    if (index >= 0 && index < tiles.size()) {
        return tiles[index];
    }
    return -1;
}

std::vector<int> TilemapSystem::getTilesInRadius(int index, int w, int radius) {
    std::vector<int> tileIndices;
    int currentIndex = index-(w*radius)-radius;
    for(int i = 0; i < radius*2+1; i++) {
        for (int j = 0; j < radius*2+1; j++) {
            tileIndices.push_back(currentIndex);
            currentIndex++;
        }
        currentIndex += w;
        currentIndex -= radius*2+1;
    }
    return tileIndices;
}

int TilemapSystem::positionToTileIndex(Transform& t, Tilemap& tilemap, int w) {
    int xTile = std::floor(t.x/tilemap.tileSize);
    int yTile = std::floor(t.y/tilemap.tileSize);
    return xTile + (yTile * w);
}
