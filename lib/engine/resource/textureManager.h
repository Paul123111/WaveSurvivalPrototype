#ifndef WAVESURVIVALPROTOTYPE_TEXTUREMANAGER_H
#define WAVESURVIVALPROTOTYPE_TEXTUREMANAGER_H

#include <string>
#include <vector>
#include "SDL3/SDL_render.h"

class TextureManager
{
private:
    std::vector<SDL_Texture*> m_textures;
    std::vector<std::string> m_pathNames;
public:
    int load(SDL_Renderer* renderer, const std::string& filePath);
    int getId(const std::string& filePath);
    SDL_Texture* get(int textureId) const;
};

#endif //WAVESURVIVALPROTOTYPE_TEXTUREMANAGER_H
