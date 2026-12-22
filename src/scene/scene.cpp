#include "scene.h"

#include "component/constrain.h"
#include "component/gravity.h"
#include "component/hitbox.h"
#include "component/rigidbody.h"
#include "../component/jump.h"
#include "../component/playerWalkInput.h"

void Scene::createPlayer(EntityManager& ents) {
    int entityId = ents.createEntity(100.f, 100.f);
    ents.addSprite(entityId, "PrototypeTiles.png", 96.f, 96.f, 32.f, 32.f);
    ents.add<Rigidbody>(entityId);
    ents.add<PlayerWalkInput>(entityId, 300.f);
    ents.add<Gravity>(entityId, 100.f, 200.f);
    ents.add<Jump>(entityId, 800.f);
    ents.add<Hitbox>(entityId, 32.f, 32.f);
    ents.add<Constrain>(entityId, 0.f, -200.f, 800.f, 520.f);
}
