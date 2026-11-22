#ifndef WAVESURVIVALPROTOTYPE_TILEMAP_H
#define WAVESURVIVALPROTOTYPE_TILEMAP_H

#include <vector>

// TODO tilemap should be an array that renders a lot of tiles in one batch
// it will support one texture
//
// spriteRow will be calculated by taking (texture->w)/tileSize
// assert error if the texture is not evenly divisible by tileSize
//
// an int x in the tiles array picks the texture rect
// tileSize * (x%spriteRow, (x/spriteRow).floor(), 1, 1)
//
// tilemap holds an id to a tilemapData stored in the world

struct Tilemap
{
    float tileSize = 32;
    int tilemapId = 0;
    int textureId = 0;
    bool collision = false;
};

struct TilemapData
{
    int width = 0;
    int height = 0;
    std::vector<int> tiles;
};

#endif //WAVESURVIVALPROTOTYPE_TILEMAP_H
