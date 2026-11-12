#ifndef WAVESURVIVALPROTOTYPE_ECS_H
#define WAVESURVIVALPROTOTYPE_ECS_H
#include <assert.h>
#include <sparseSet.h>
#include <utility>
#include <vector>

// so i will have an id for entities and store components in sparse sets eventually
// for now, i will take the naive approach and assume all entities have one of each component

struct EntityId
{
    int id;
};

template <typename T>
class ComponentArray
{
private:
    std::vector<T> components;
    SparseSet sparseSet;

public:
    ComponentArray(int maxEntities) : sparseSet(maxEntities) {}

    T& getComponentById(EntityId id) {
        int index = sparseSet.searchValue(id.id);
        assert(index != -1);
        return components[index];
    }

    void addComponent(EntityId id, T component) {
        sparseSet.insertValue(id.id);
        components.push_back(std::move(component));
    }

    T& getComponentAtIndex(int index) {
        assert (index < components.size() && index >= 0);
        return components[index];
    }

    int getNumComponents() {
        return components.size();
    }
};

#endif //WAVESURVIVALPROTOTYPE_ECS_H
