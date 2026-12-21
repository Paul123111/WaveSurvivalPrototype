#include "textureManager.h"
#include <algorithm>
#include <iostream>
#include <ostream>

#include "SDL3_image/SDL_image.h"

int TextureManager::load(const std::string& filePath) {
    // check if already loaded
    if (int idExists = getId(filePath); idExists != -1) {
        return idExists;
    }
    // load texture
    SDL_Surface* surface = IMG_Load(("res/img/" + filePath).c_str());
    if (!surface) {
        SDL_Log("IMG_Load failed: %s", SDL_GetError());
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    if (texture == nullptr) {
        SDL_Log( "Unable to create texture from loaded pixels! SDL error: %s\n", SDL_GetError() );
    }
    SDL_DestroySurface(surface);

    m_textures.push_back(texture);
    m_pathNames.push_back(filePath);
    return static_cast<int>(m_textures.size()-1);
}

int TextureManager::getId(const std::string& filePath) {
    auto textureExists = std::find(m_pathNames.begin(), m_pathNames.end(), filePath);
    if (textureExists != m_pathNames.end()) {
        return static_cast<int>(textureExists - m_pathNames.begin());
    }
    return -1;
}

SDL_Texture* TextureManager::get(const int textureId) const {
    if (textureId < m_textures.size() && textureId >= 0) {
        return m_textures[textureId];
    }
    std::cout << "Texture " << textureId << " not found" << std::endl;
    return nullptr;
}

void TextureManager::setRenderer(SDL_Renderer* renderer) {
    m_renderer = renderer;
}
