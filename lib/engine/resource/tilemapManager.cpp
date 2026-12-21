#include "tilemapManager.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <lodepng.h>

int TilemapManager::load(const std::string& filename) {
    // check if already loaded
    if (int idExists = getId(filename); idExists != -1) {
        return idExists;
    }
    // the vector image uses 4 bytes per pixel, ordered RGBARGBA
    std::vector<unsigned char> image;
    unsigned width, height;
    // get pixels in png
    if(unsigned error = lodepng::decode(image, width, height, "res/tilemap/" + filename)) {
        std::cout << "decoder error " << error << ": " << lodepng_error_text(error) << std::endl;
    }
    // assign pixels in image to different tiles based on the m_colourToTile vector
    std::vector<int> tiles;
    for (int i = 0; i < image.size(); i+=4) {
        RGBA pixel = {image[i], image[i+1], image[i+2], image[i+3]};
        for (int j = 0; j < m_colourToTile.size(); j++) {
            if (pixel == m_colourToTile[j]) {
                tiles.push_back(j);
                break;
            }
            // if no colour in vector matched
            if (j == m_colourToTile.size() - 1) {
                tiles.push_back(-1);
            }
        }
    }
    TilemapData tilemapData = {static_cast<int>(width), static_cast<int>(height), tiles};
    m_tilemapDataVector.push_back(tilemapData);
    m_filenames.push_back(filename);
    return static_cast<int>(m_filenames.size()-1);
}

int TilemapManager::getId(const std::string& filename) {
    auto tilemapDataExists = std::find(m_filenames.begin(), m_filenames.end(), filename);
    if (tilemapDataExists != m_filenames.end()) {
        return static_cast<int>(tilemapDataExists - m_filenames.begin());
    }
    return -1;
}

const TilemapData& TilemapManager::get(int tilemapDataId) const {
    assert(tilemapDataId < m_tilemapDataVector.size() && tilemapDataId >= 0);
    return m_tilemapDataVector[tilemapDataId];
}
