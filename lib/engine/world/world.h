#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include <algorithm>
#include "entityManager.h"
#include "../resource/textureManager.h"
#include "scene.h"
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

    // this is a fairly naive approach, if it causes performance issues it could be optimised
    template <typename... Ts>
    std::vector<int> view() {
        std::vector<std::vector<int>> idVectors;
        // create a vector of vectors from every component type given to view
        (idVectors.push_back(std::move(entities.getIds<Ts>())), ...);
        // std::set_intersection requires sorted vectors
        for (auto & ids : idVectors) {
            std::sort(ids.begin(), ids.end());
        }
        // calculate the result from the vector of vectors
        std::vector<int> result;
        if (sizeof...(Ts) != 0) {
            result = idVectors[0];
        }
        for (int i = 1; i < idVectors.size(); i++) {
            std::vector<int> next;
            std::set_intersection(result.begin(), result.end(), idVectors[i].begin(), idVectors[i].end(), std::back_inserter(next));
            result = std::move(next);
        }
        return result;
    }

    template <typename T>
    T& get(int entityId) {
        return entities.get<T>(entityId);
    }
};

#endif //WAVESURVIVALPROTOTYPE_WORLD_H
