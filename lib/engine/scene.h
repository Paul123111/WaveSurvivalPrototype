#ifndef WAVESURVIVALPROTOTYPE_WORLD_H
#define WAVESURVIVALPROTOTYPE_WORLD_H

#include <ecs.h>
#include "systemResources.h"
#include "components/spriteComponent.h"
#include "components/transformComponent.h"

class Scene
{
private:
    friend class SystemRenderer;
    const int MAX_ENTITIES = 32;
    ComponentArray<TransformComponent> m_transforms = ComponentArray<TransformComponent>(MAX_ENTITIES);
    ComponentArray<SpriteComponent> m_sprites = ComponentArray<SpriteComponent>(MAX_ENTITIES);
public:
    virtual void initScene(TextureManager& textureManager); // will eventually support multiple scenes - just one for now
};

#endif //WAVESURVIVALPROTOTYPE_WORLD_H
