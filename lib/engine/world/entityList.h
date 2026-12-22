#ifndef WAVESURVIVALPROTOTYPE_ENTITYLIST_H
#define WAVESURVIVALPROTOTYPE_ENTITYLIST_H

#include <any>
#include <functional>
#include <typeindex>
#include "ecs.h"

class EntityList
{
private:
    std::unordered_map<std::type_index, std::any> pools;
    const int MAX_ENTITIES = 32;
public:
    template <typename T, typename... Args>
    T& add(int entityId, Args&&... args) {
        if (pools.find(typeid(T)) == pools.end()) {
            pools[typeid(T)] = ComponentVector<T>(MAX_ENTITIES);
        }
        T component = T{std::forward<Args>(args)...};
        auto& vec = std::any_cast<ComponentVector<T>&>(pools[typeid(T)]);
        vec.add(entityId, component);
        return vec.get(entityId);
    }

    template <typename T>
    T& get(int entityId) {
        assert(pools.find(typeid(T)) != pools.end());
        return std::any_cast<ComponentVector<T>&>(pools[typeid(T)]).get(entityId);
    }

    template <typename T>
    std::vector<int> getIds() {
        if (pools.find(typeid(T)) == pools.end()) {
            return std::vector<int>{};
        }
        return std::any_cast<ComponentVector<T>&>(pools[typeid(T)]).sparseSet.getDenseSet();
    }

    void clear() {
        pools.clear();
    }
};

#endif //WAVESURVIVALPROTOTYPE_ENTITYLIST_H
