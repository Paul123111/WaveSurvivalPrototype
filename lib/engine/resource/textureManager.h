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
    SDL_Renderer* m_renderer = nullptr;
public:
    int load(const std::string& filePath);
    int getId(const std::string& filePath);
    SDL_Texture* get(int textureId) const;
    void setRenderer(SDL_Renderer* renderer);
};

#endif //WAVESURVIVALPROTOTYPE_TEXTUREMANAGER_H
