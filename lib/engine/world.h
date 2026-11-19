#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include "entityManager.h"
#include "systemManager.h"
#include "component/sprite.h"
#include "component/transform.h"
#include "textureSystem.h"

// TODO later on i may need a persistent set that stays even when changing scenes
// TODO (resources and component pool maps) + (systems vector) as part of world
// TODO view method

struct World
{
    SystemManager systems;
    EntityManager entities;
    TextureManager resources = TextureManager(nullptr);

    // almost everything will have a transform and sprite anyway, so this is a function to create it quickly
    int createEntityWithSprite(float x, float y, const std::string& filePath) {
        int entityId = entities.addEntity<Transform>(x, y);
        int textureId = resources.loadTextureFromFile(filePath);
        entities.add<Sprite>(entityId, textureId);
        return entityId;
    }
};


#endif //WAVESURVIVALPROTOTYPE_WORLD_H
