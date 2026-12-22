#include "entityManager.h"

#include "component/sprite.h"
#include "component/transform.h"

EntityManager::EntityManager(TextureManager& textures, TilemapManager& tilemaps) : m_textures(textures), m_tilemaps(tilemaps) {}

int EntityManager::createEntity(float x, float y) {
    m_ents.add<Transform>(m_nextId, x, y);
    return m_nextId++;
}

void EntityManager::addSprite(int entityId, std::string filename, float rectX, float rectY, float rectW, float rectH) {
    int textureId = m_textures.load(filename);
    m_ents.add<Sprite>(entityId, textureId, rectX, rectY, rectW, rectH);
}

void EntityManager::addTilemap(int entityId, std::string tilemapFilename, std::string textureFilename, float tileSize, bool collision) {
    int tilemapId = m_tilemaps.load(tilemapFilename);
    int textureId = m_textures.load(textureFilename);
    m_ents.add<Tilemap>(entityId, tileSize, tilemapId, textureId, collision);
}

void EntityManager::clear() {
    m_ents.clear();
}
