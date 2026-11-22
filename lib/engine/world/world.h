#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include "entityManager.h"
#include "../resource/textureManager.h"
#include "scene.h"
#include "../system/InputSystem.h"
#include "component/tilemap.h"
#include "resource/tilemapDataManager.h"

// TODO later on i may need a persistent set that stays even when changing scenes
// TODO view method
// so that every entity id with a specific set of components can be fetched

struct World
{
    EntityManager entities;
    TextureManager textures;
    std::vector<System> systems;
    TilemapDataManager tilemapDataManager;

    // almost everything will have a transform and sprite anyway, so this is a function to create it quickly
    int createEntityWithSprite(const EngineEntityData& data);
    void load(SceneContext& scene);
    int createTilemapEntity(int tileSize, std::string tilemapFilename, std::string textureFilename, bool hasCollision);
};

#endif //WAVESURVIVALPROTOTYPE_WORLD_H
