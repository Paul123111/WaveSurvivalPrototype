#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include <functional>
#include "entityManager.h"

class Engine; // forward declaration

struct Scene
{
    static constexpr int MAX_ENTITIES = 32;
    EntityManager ents = EntityManager(MAX_ENTITIES);
    std::function<void(Scene&, Engine&)> init;
    std::function<void(Scene&, Engine&)> input;
    // std::function<void()> update;
    std::function<void(Scene&, Engine&)> render;
    // std::function<void()> exit;
};

#endif //WAVESURVIVALPROTOTYPE_WORLD_H
