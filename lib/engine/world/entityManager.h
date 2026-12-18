#ifndef WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H
#define WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H

#include <algorithm>
#include <functional>
#include <typeindex>
#include "ecs.h"

class EntityManager
{
private:
    int m_nextId = 0;
    std::unordered_map<std::type_index, void*> pools;
    const int MAX_ENTITIES = 32;
public:
    template <typename T, typename... Args>
    T& add(int entityId, Args&&... args) {
        if (pools.find(typeid(T)) == pools.end()) {
            pools[typeid(T)] = new ComponentVector<T>(MAX_ENTITIES);
        }
        T component = T{std::forward<Args>(args)...};
        auto* vec = getAll<T>();
        vec->add(entityId, component);
        return vec->get(entityId);
    }

    template <typename T>
    T& get(int entityId) {
        assert(pools.find(typeid(T)) != pools.end());
        return static_cast<ComponentVector<T>*>(pools[typeid(T)])->get(entityId);
    }

    template <typename T>
    ComponentVector<T>* getAll() {
        if (pools.find(typeid(T)) == pools.end()) {
            return nullptr;
        }
        return static_cast<ComponentVector<T>*>(pools[typeid(T)]);
    }

    template <typename T>
    std::vector<int> getIds() {
        if (pools.find(typeid(T)) == pools.end()) {
            return std::vector<int>{};
        }
        return static_cast<ComponentVector<T>*>(pools[typeid(T)])->sparseSet.getDenseSet();
    }

    template <typename T, typename... Args>
    int addEntity(Args&&... args) {
        add<T>(m_nextId, std::forward<Args>(args)...);
        return m_nextId++;
    }

    template <typename... Ts>
    std::vector<int> view() {
        std::vector<std::vector<int>> idVectors;
        // create a vector of vectors from every component type given to view
        (idVectors.push_back(std::move(getIds<Ts>())), ...);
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
