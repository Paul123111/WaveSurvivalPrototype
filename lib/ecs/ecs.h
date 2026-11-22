#ifndef WAVESURVIVALPROTOTYPE_ECS_H
#define WAVESURVIVALPROTOTYPE_ECS_H

#include <cassert>
#include <iostream>
#include <ostream>
#include <sparseSet.h>
#include <utility>
#include <vector>

template <typename T>
class ComponentVector
{
private:
    std::vector<T> components;
public:
    SparseSet sparseSet;

    ComponentVector(int maxEntities) : sparseSet(maxEntities) {}

    bool contains(int entityId) const {
        return sparseSet.searchIndex(entityId) != -1;
    }

    T& get(int entityId) {
        int index = sparseSet.searchIndex(entityId);
        if (index == -1) {
            std::string error = "Entity does not have component ";
            error.append(typeid(T).name());
            std::cout << error << std::endl;
            assert(index != -1);
        }
        return components[index];
    }

    void add(int entityId, T component) {
        if (sparseSet.insertValue(entityId)) {
            components.push_back(std::move(component));
        }
    }

    void remove(int entityId) {
        int index = sparseSet.searchIndex(entityId);
        if (sparseSet.deleteValue(entityId)) {
            components.erase(components.begin() + index);
        }
    }

    std::vector<T> getVector() {
        return components;
    }

    std::vector<int> getIds() const {
        return sparseSet.getDenseSet();
    }
};

#endif //WAVESURVIVALPROTOTYPE_ECS_H
