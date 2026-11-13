#ifndef WAVESURVIVALPROTOTYPE_ECS_H
#define WAVESURVIVALPROTOTYPE_ECS_H
#include <cassert>
#include <sparseSet.h>
#include <utility>
#include <vector>

template <typename T>
class ComponentArray
{
private:
    std::vector<T> components;
public:
    SparseSet sparseSet;

    ComponentArray(int maxEntities) : sparseSet(maxEntities) {}

    T& getComponent(int entityId) {
        int index = sparseSet.searchValue(entityId);
        assert(index != -1);
        return components[index];
    }

    void addComponent(int entityId, T component) {
        sparseSet.insertValue(entityId);
        components.push_back(std::move(component));
    }
};

#endif //WAVESURVIVALPROTOTYPE_ECS_H
