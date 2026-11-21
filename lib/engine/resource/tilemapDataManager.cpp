#include "tilemapDataManager.h"

#include <algorithm>
#include <cassert>
#include <iostream>

int TilemapDataManager::load(const std::string& filename) {
    // TODO serialize file into tilemapData
    TilemapData tilemapData = {};

    m_tilemapDataVector.push_back(tilemapData);
    m_filenames.push_back(filename);
    return static_cast<int>(m_filenames.size()-1);
}

int TilemapDataManager::getId(const std::string& filename) {
    auto tilemapDataExists = std::find(m_filenames.begin(), m_filenames.end(), filename);
    if (tilemapDataExists != m_filenames.end()) {
        return static_cast<int>(tilemapDataExists - m_filenames.begin());
    }
    return -1;
}

const TilemapData& TilemapDataManager::get(int tilemapDataId) const {
    assert(tilemapDataId < m_tilemapDataVector.size() && tilemapDataId >= 0);
    return m_tilemapDataVector[tilemapDataId];
}
