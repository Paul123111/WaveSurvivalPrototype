#ifndef WAVESURVIVALPROTOTYPE_TILEMAPDATAMANAGER_H
#define WAVESURVIVALPROTOTYPE_TILEMAPDATAMANAGER_H

#include <array>
#include <string>
#include <vector>
#include "component/tilemap.h"

using RGBA = std::array<unsigned char, 4>;

class TilemapDataManager
{
private:
    std::vector<TilemapData> m_tilemapDataVector;
    std::vector<std::string> m_filenames;
    std::vector<RGBA> m_colourToTile = {
        {0, 0, 0, 255},
        {255, 0, 0, 255}
    };
public:
    int load(const std::string& filename);
    int getId(const std::string& filename);
    const TilemapData& get(int tilemapDataId) const;
};

#endif //WAVESURVIVALPROTOTYPE_TILEMAPDATAMANAGER_H
