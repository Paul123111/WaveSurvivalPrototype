#include "sceneList.h"

void SceneList::createTestScene(EntityManager& ents, TextureManager& t, World& w) {
    ents.createEntityWithSprite(t, w, 100.f, 100.f, "PrototypeTiles.png");
    ents.createEntityWithSprite(t, w, -64.f, 64.f, "PrototypeTiles.png");
    ents.createEntityWithSprite(t, w, 200.f, 250.f, "02-potion.png");
}
