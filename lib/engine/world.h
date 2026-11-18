#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include <any>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "ecs.h"

// TODO later on i may need a persistent set that stays even when changing scenes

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
