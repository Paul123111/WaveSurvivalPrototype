#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include <any>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "ecs.h"

// TODO allow new componentVectors to be made without having to know them
// i will leave it for today i might go back to the original commit
// but what i should be using is a type index with a void* pointer
// so i can safely static cast new ComponentVectors to the pools
// and this means i can then put components in game logic

class World
{
private:
    std::unordered_map<std::type_index, void*> pools;
    const int MAX_ENTITIES = 32;
public:
    World() = default;

    template <typename T, typename... Args>
    T& emplace(int entityId, Args&&... args) {
        if (pools.find(typeid(T)) == pools.end()) {
            pools[typeid(T)] = new ComponentVector<T>(MAX_ENTITIES);
        }
        T component = T{std::forward<Args>(args)...};
        auto* vec = getComponentVector<T>();
        vec->addComponent(entityId, component);
        return vec->getComponent(entityId);
    }

    template <typename T>
    ComponentVector<T>* getComponentVector() {
        if (pools.find(typeid(T)) == pools.end()) {
            return nullptr;
        }
        return static_cast<ComponentVector<T>*>(pools[typeid(T)]);
    }

};


#endif //WAVESURVIVALPROTOTYPE_WORLD_H
