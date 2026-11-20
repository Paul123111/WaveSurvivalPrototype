#ifndef WAVESURVIVALPROTOTYPE_TILEMAP_H
#define WAVESURVIVALPROTOTYPE_TILEMAP_H
#include <array>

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
    int tileSize = 32;
    int tilemapId = 0;
    int textureId = 0;
    bool collision = false;
};

struct TilemapData
{
    static constexpr int w = 16;
    static constexpr int h = 16;
    std::array<int, w*h> tiles;
};

#endif //WAVESURVIVALPROTOTYPE_TILEMAP_H
