#ifndef WAVESURVIVALPROTOTYPE_SYSTEMRESOURCES_H
#define WAVESURVIVALPROTOTYPE_SYSTEMRESOURCES_H

#include <string>
#include <unordered_map>
#include "SDL3/SDL_render.h"

class TextureManager
{
private:
    std::unordered_map<std::string, SDL_Texture*> m_textures;
    SDL_Renderer* m_renderer;
public:
    TextureManager(SDL_Renderer* renderer);
    SDL_Texture* loadTextureFromFile(std::string filePath);
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMRESOURCES_H
