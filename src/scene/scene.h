#ifndef WAVESURVIVALPROTOTYPE_SCENE_H
#define WAVESURVIVALPROTOTYPE_SCENE_H

#include "engine.h"
#include "system/InputManager.h"
#include "world/entityManager.h"

namespace Scene
{
    void createPlayer(EntityManager& ents);
    void testScene(EntityManager& ents, Bindings& bindings, std::vector<System>& systems);
}

#endif //WAVESURVIVALPROTOTYPE_SCENE_H
