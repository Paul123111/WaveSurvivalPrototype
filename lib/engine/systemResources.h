#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRESOURCES_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRESOURCES_H

#include <string>
#include <vector>
#include "SDL3/SDL_render.h"

// Note: does not currently support texture deletion

class TextureManager
{
private:
    std::vector<SDL_Texture*> m_textures;
    std::vector<std::string> m_pathNames;
    SDL_Renderer* m_renderer = nullptr;
public:
    explicit TextureManager(SDL_Renderer* renderer);
    int loadTextureFromFile(const std::string& filePath);
    int getTextureId(const std::string& filePath);
    SDL_Texture* getTexture(int textureId) const;
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRESOURCES_H
