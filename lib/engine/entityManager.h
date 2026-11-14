#ifndef WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H
#define WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H

#include <ecs.h>
#include "components/spriteComponent.h"
#include "components/transformComponent.h"

// EntityManager is a collection of ComponentArrays
// it mainly exists to handle creating and destroying entity ids

class EntityManager
{
private:
    int m_nextId = 0;
    int m_maxEntities = 0;
public:
    ComponentArray<TransformComponent> transforms;
    ComponentArray<SpriteComponent> sprites;
    EntityManager(int maxEntities);
    // make a new entity with a transform and then return its id
    int CreateEntity(const TransformComponent& transform);
};

#endif //WAVESURVIVALPROTOTYPE_ENTITYMANAGER_H
