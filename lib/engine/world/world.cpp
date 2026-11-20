#include "world.h"
#include "component/sprite.h"
#include "component/transform.h"

void World::load(SceneContext& scene) {
    for (const auto& entity : scene.entities) {
        createEntityWithSprite(entity);
    }
}

int World::createEntityWithSprite(const EngineEntityData& data) {
    int entityId = entities.addEntity<Transform>(data.x, data.y);
    int textureId = textures.getId(data.texturePath);
    entities.add<Sprite>(entityId, textureId, data.textureRectX, data.textureRectY, data.textureRectW, data.textureRectH);
    return entityId;
}

