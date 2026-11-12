#ifndef WAVESURVIVALPROTOTYPE_ECS_H
#define WAVESURVIVALPROTOTYPE_ECS_H
#include <algorithm>
#include <cstdint>

// so i will have an id for entities and store components in sparse sets eventually
// for now, i will take the naive approach and assume all entities have one of each component

struct EntityId
{
    uint32_t id;
};

template <typename T>
class ComponentArray
{
private:
    T* components;

public:
    ComponentArray(int maxEntities) {
        components = new T[maxEntities];
    }

    T& getComponentById(EntityId id) {
        return components[id.id];
    };

    void addComponent(EntityId id, T component) {
        components[id.id] = std::move(component);
    }

    T* getComponents() {
        return components;
    }
};

#endif //WAVESURVIVALPROTOTYPE_ECS_H
