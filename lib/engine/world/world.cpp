#include "world.h"
#include "component/sprite.h"
#include "component/transform.h"

void World::load(SceneContext& scene) {
    for (const auto& entity : scene.entities) {
        createEntityWithSprite(entity.x, entity.y, entity.texturePath);
    }
}

int World::createEntityWithSprite(float x, float y, const std::string& filePath) {
    int entityId = entities.addEntity<Transform>(x, y);
    int textureId = textures.getId(filePath);
    entities.add<Sprite>(entityId, textureId);
    return entityId;
}

