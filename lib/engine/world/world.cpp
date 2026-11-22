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

int World::createTilemapEntity(int tileSize, std::string tilemapFilename, std::string textureFilename, bool hasCollision) {
    int entityId = entities.addEntity<Transform>(0.f, 0.f);
    int tilemapDataId = tilemapDataManager.load(tilemapFilename);
    int textureId = textures.getId(textureFilename);
    entities.add<Tilemap>(entityId, static_cast<float>(tileSize), tilemapDataId, textureId, hasCollision);
    return entityId;
}

