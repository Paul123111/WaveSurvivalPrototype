#include "systemResources.h"
#include "SDL3_image/SDL_image.h"

TextureManager::TextureManager(SDL_Renderer* renderer) {
    m_renderer = renderer;
}

SDL_Texture* TextureManager::loadTextureFromFile(std::string filePath) {
    if (m_textures.find(filePath) != m_textures.end()) {
        return m_textures[filePath];
    }
    SDL_Surface* surface = IMG_Load(filePath.c_str());
    if (!surface) {
        SDL_Log("IMG_Load failed: %s", SDL_GetError());
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    if (texture == nullptr) {
        SDL_Log( "Unable to create texture from loaded pixels! SDL error: %s\n", SDL_GetError() );
    }
    SDL_DestroySurface(surface);
    m_textures.insert(std::pair<std::string, SDL_Texture*>(filePath, texture));
    return texture;
}
