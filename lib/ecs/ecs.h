#ifndef WAVESURVIVALPROTOTYPE_ECS_H
#define WAVESURVIVALPROTOTYPE_ECS_H

#include <cassert>
#include <iostream>
#include <ostream>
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
        int index = sparseSet.searchIndex(entityId);
        assert(index != -1);
        return components[index];
    }

    void addComponent(int entityId, T component) {
        sparseSet.insertValue(entityId);
        components.push_back(std::move(component));
    }

    std::vector<T> getComponentsVector() {
        return components;
    }
};

#endif //WAVESURVIVALPROTOTYPE_ECS_H
