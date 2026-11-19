#include "sceneList.h"

void SceneList::createTestScene(World& w) {
    w.createEntityWithSprite(100.f, 100.f, "PrototypeTiles.png");
    w.createEntityWithSprite(-64.f, 64.f, "PrototypeTiles.png");
    w.createEntityWithSprite(200.f, 250.f, "02-potion.png");
}
