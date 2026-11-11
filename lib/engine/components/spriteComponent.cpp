#include "spriteComponent.h"

#include <iostream>
#include <ostream>

#include "SDL3_image/SDL_image.h"

SpriteComponent::SpriteComponent(std::string path, int x, int y, SDL_Renderer* renderer) :
    m_x(x), m_y(y) {
    std::cout << "Making real SpriteComponent" << std::endl;
    loadFromFile(path, renderer);
}

SpriteComponent::SpriteComponent() {
    std::cout << "Making blank SpriteComponent" << std::endl;
}

void SpriteComponent::render(SDL_Renderer* renderer) {
    SDL_FRect dstRect{ static_cast<float>(m_x), static_cast<float>(m_y),
        static_cast<float>(m_width), static_cast<float>(m_height) };
    if (!SDL_RenderTexture(renderer, m_texture, nullptr, &dstRect)) {
        SDL_Log("RenderTexture failed: %s", SDL_GetError());
    }
}

void SpriteComponent::destroy() {
    if (m_texture) {
        SDL_DestroyTexture(m_texture);
    }
}

void SpriteComponent::loadFromFile(std::string path, SDL_Renderer* renderer) {
    destroy();
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        SDL_Log("IMG_Load failed: %s", SDL_GetError());
    }
    m_texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (m_texture == nullptr) {
        SDL_Log( "Unable to create texture from loaded pixels! SDL error: %s\n", SDL_GetError() );
    }
    m_width = surface->w;
    m_height = surface->h;
    SDL_DestroySurface(surface);
}

SpriteComponent::~SpriteComponent() {
    std::cout << "Destroying SpriteComponent" << std::endl;
    destroy();
}

SpriteComponent::SpriteComponent(SpriteComponent&& other) noexcept
    : m_texture(std::exchange(other.m_texture, nullptr)),
    m_width(other.m_width), m_height(other.m_height), m_x(other.m_x), m_y(other.m_y) {}

SpriteComponent& SpriteComponent::operator=(SpriteComponent&& other) noexcept {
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
