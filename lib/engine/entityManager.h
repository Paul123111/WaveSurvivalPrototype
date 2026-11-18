#ifndef WAVESURVIVALPROTOTYPE_SCENE_H
#define WAVESURVIVALPROTOTYPE_SCENE_H

#include <functional>

#include "resourceManagers.h"
#include "world.h"
#include "component/spriteComponent.h"
#include "component/transformComponent.h"

class EntityManager
{
private:
    int m_nextId = 0;
public:
    // almost everything will have a transform and sprite anyway, so this is a function to create it quickly
    int createEntityWithSprite(TextureManager& manager, World& world,  float x, float y, const std::string& filePath) {
        world.emplace<Transform>(m_nextId, x, y);
        int textureId = manager.loadTextureFromFile(filePath);
        auto* texture = manager.getTexture(textureId);
        world.emplace<Sprite>(m_nextId, textureId, texture->w, texture->h);
        return m_nextId++;
    }

    template <typename T, typename... Args>
    int createEntity(World& world, Args&&... args) {
        world.emplace<T>(m_nextId, std::forward<Args>(args)...);
        return m_nextId++;
    }

    template <typename T, typename... Args>
    T& addComponent(World& world, int entityId, Args&&... args) {
        return world.emplace<T>(entityId, std::forward<Args>(args)...);
    }
};

#endif //WAVESURVIVALPROTOTYPE_SCENE_H
