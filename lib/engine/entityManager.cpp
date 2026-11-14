#include "entityManager.h"

EntityManager::EntityManager(int maxEntities) :
    transforms(maxEntities),
    sprites(maxEntities),
    m_maxEntities(maxEntities) {}

int EntityManager::CreateEntity(const TransformComponent& transform) {
    const int currentId = m_nextId;
    transforms.addComponent(currentId, transform);
    m_nextId++;
    return currentId;
}
