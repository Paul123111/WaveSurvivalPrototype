#ifndef WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H
#define WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H

#include <string>
#include <utility>

#include "SDL3/SDL_render.h"

class SpriteComponent
{
private:
    SDL_Texture* m_texture;
    int m_width, m_height = 0;
    int m_x, m_y = 0;
public:
    void render(SDL_Renderer* renderer);
    void loadFromFile(std::string path, SDL_Renderer* renderer);
    void destroy();
    SpriteComponent();
    SpriteComponent(std::string path, int x, int y, SDL_Renderer* renderer);

    // move and copy operators are changed so that replacing an element in an array does not cause problems with the texture
    ~SpriteComponent();

    SpriteComponent(const SpriteComponent&) = delete;
    SpriteComponent& operator=(const SpriteComponent&) = delete;

    SpriteComponent(SpriteComponent&& other) noexcept
        : m_texture(std::exchange(other.m_texture, nullptr)),
        m_width(other.m_width), m_height(other.m_height), m_x(other.m_x), m_y(other.m_y) {}
    SpriteComponent& operator=(SpriteComponent&& other) noexcept {
        if (this != &other) {
            if (m_texture) SDL_DestroyTexture(m_texture);  // free what we had
            m_texture = std::exchange(other.m_texture, nullptr);  // steal theirs
            m_x = other.m_x;
            m_y = other.m_y;
            m_width = other.m_width;
            m_height = other.m_height;
        }
        return *this;
    }
};


#endif //WAVESURVIVALPROTOTYPE_SPRITECOMPONENT_H
