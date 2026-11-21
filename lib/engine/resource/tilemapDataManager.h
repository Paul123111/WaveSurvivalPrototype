#ifndef WAVESURVIVALPROTOTYPE_TILEMAPDATAMANAGER_H
#define WAVESURVIVALPROTOTYPE_TILEMAPDATAMANAGER_H

#include <string>
#include <vector>
#include "component/tilemap.h"

class TilemapDataManager
{
private:
    std::vector<TilemapData> m_tilemapDataVector;
    std::vector<std::string> m_filenames;
public:
    int load(const std::string& filename);
    int getId(const std::string& filename);
    const TilemapData& get(int tilemapDataId) const;
};

#endif //WAVESURVIVALPROTOTYPE_TILEMAPDATAMANAGER_H
