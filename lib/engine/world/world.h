#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include "entityManager.h"
#include "../resource/textureManager.h"
#include "scene.h"
#include "../system/InputSystem.h"

// TODO later on i may need a persistent set that stays even when changing scenes
// TODO view method

struct World
{
    EntityManager entities;
    TextureManager textures;
    std::vector<std::function<void(World&, KeyArray&)>> systems;

    // almost everything will have a transform and sprite anyway, so this is a function to create it quickly
    int createEntityWithSprite(float x, float y, const std::string& filePath);
    void load(SceneContext& scene);
};

#endif //WAVESURVIVALPROTOTYPE_WORLD_H
