#ifndef WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H
#define WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H

#include <algorithm>
#include "entityList.h"
#include "resource/textureManager.h"
#include "resource/tilemapManager.h"

class EntityManager
{
private:
    EntityList m_ents;
    TextureManager& m_textures;
    TilemapManager& m_tilemaps;
    int m_nextId = 0;
public:
    EntityManager(TextureManager& textures, TilemapManager& tilemaps);
    void clear();
    int createEntity(float x, float y); // transform
    // for creating components with engine level resource managers
    void addSprite(int entityId, std::string filename, float rectX, float rectY, float rectW, float rectH);
    void addTilemap(int entityId, std::string tilemapFilename, std::string textureFilename, float tileSize, bool hasCollision);
    // for creating any other components
    template <typename T, typename... Args>
    void add(int entityId, Args&&... args) {
        m_ents.add<T>(entityId, std::forward<Args>(args)...);
    }
    // for getting any individual component
    // TODO maybe return a tuple of components in view rather than ids to stop having to lookup every component twice
    template <typename T>
    T& get(int entityId) {
        return m_ents.get<T>(entityId);
    }
    // for getting a list of all entity ids that have all component types given
    template <typename... Ts>
    std::vector<int> view() {
        std::vector<std::vector<int>> idVectors;
        // create a vector of vectors from every component type given to view
        (idVectors.push_back(std::move(m_ents.getIds<Ts>())), ...);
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

};

#endif //WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H
