#ifndef WAVESURVIVALPROTOTYPE_SYSTEMMANAGER_H
#define WAVESURVIVALPROTOTYPE_SYSTEMMANAGER_H

#include <typeindex>
#include <unordered_map>

// TODO systems should just be functions

class SystemManager
{
private:
    std::unordered_map<std::type_index, void*> systems;
public:
    template <typename T, typename... Args>
    void add(Args&&... args) {
        if (systems.find(typeid(T)) == systems.end()) {
            systems[typeid(T)] = new T{std::forward<Args>(args)...};
        }
    }

    template <typename T>
    T* get() {
        if (systems.find(typeid(T)) == systems.end()) {
            return nullptr;
        }
        return static_cast<T*>(systems[typeid(T)]);
    }
};

#endif //WAVESURVIVALPROTOTYPE_SYSTEMMANAGER_H
