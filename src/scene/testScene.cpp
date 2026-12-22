#include "testScene.h"
#include "action.h"
#include "scene.h"
#include "../system/moveSystem.h"

void TestScene::testScene(EntityManager& ents, Bindings& bindings, std::vector<System>& systems) {
    // scenes are set using functions, adding the input bindings, entities, and systems that will run on scene startup
    systems = {
        MoveSystem::jump,
        MoveSystem::move,
    };

    bindings.setBinding("w", +Action::Jump);
    bindings.setBinding("space", +Action::Jump);
    bindings.setBinding("up arrow", +Action::Jump);
    bindings.setBinding("a", +Action::MoveLeft);
    bindings.setBinding("left arrow", +Action::MoveLeft);
    bindings.setBinding("d", +Action::MoveRight);
    bindings.setBinding("right arrow", +Action::MoveRight);

    Scene::createPlayer(ents);

    // Creating tilemaps
    int currentEntityId = ents.createEntity(0.f, 0.f);
    ents.addTilemap(currentEntityId, "testTilemap.png", "PrototypeTiles.png", 8.f, true);
    currentEntityId = ents.createEntity(0.f, 0.f);
    ents.addTilemap(currentEntityId, "testTilemap.png", "PrototypeTiles.png", 16.f, true);
    currentEntityId = ents.createEntity(0.f, 0.f);
    ents.addTilemap(currentEntityId, "testTilemap.png", "PrototypeTiles.png", 32.f, true);
}
