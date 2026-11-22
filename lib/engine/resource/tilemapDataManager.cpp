#include "tilemapDataManager.h"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <lodepng.h>

int TilemapDataManager::load(const std::string& filename) {
    //the pixels are now in the vector "image", 4 bytes per pixel, ordered RGBARGBA..., use it as texture, draw it, ...
    std::vector<unsigned char> image;
    unsigned width, height;
    if(unsigned error = lodepng::decode(image, width, height, "res/tilemap/" + filename))
        std::cout << "decoder error " << error << ": " << lodepng_error_text(error) << std::endl;

    // std::cout << image.size() << " " << width << " " << height << std::endl;
    // for (auto x : image) {
    //     std::cout << static_cast<int>(x) << " ";
    // }

    std::vector<int> tiles;
    for (int i = 0; i < image.size(); i+=4) {
        RGBA pixel = {image[i], image[i+1], image[i+2], image[i+3]};
        for (int j = 0; j < m_colourToTile.size(); j++) {
            if (pixel == m_colourToTile[j]) {
                tiles.push_back(j);
                break;
            }
            // std::cout << static_cast<int>(pixel[0]) << " " << static_cast<int>(pixel[1]) << " " << static_cast<int>(pixel[2]) << " " << static_cast<int>(pixel[3]) << std::endl;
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
