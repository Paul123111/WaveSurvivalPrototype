#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <engine.h>

#include "action.h"
#include "component/constrain.h"
#include "component/gravity.h"
#include "component/hitbox.h"
#include "component/jump.h"
#include "component/playerWalkInput.h"
#include "component/rigidbody.h"
#include "component/sprite.h"
#include "system/moveSystem.h"
#include "system/physicsSystem.h"
#include "system/tilemapSystem.h"

int main(int argc, char *argv[]) {
    // Create game engine
    Engine engine;

    SceneContext testScene = SceneContext{
        {"PrototypeTiles.png", "02-potion.png"},
        {},
        {
            MoveSystem::jump,
            MoveSystem::move,
        },
        {
            {SDL_SCANCODE_W, +Action::Jump},
            {SDL_SCANCODE_SPACE, +Action::Jump},
            {SDL_SCANCODE_UP, +Action::Jump},
            {SDL_SCANCODE_A, +Action::MoveLeft},
            {SDL_SCANCODE_LEFT, +Action::MoveLeft},
            {SDL_SCANCODE_D, +Action::MoveRight},
            {SDL_SCANCODE_RIGHT, +Action::MoveRight},
        }
    };

    // Setup and run game engine
    engine.start();
    engine.loadScene(testScene);
    auto& ents = engine.ents;
    // Creating player
    int entityId = ents.createEntity(100.f, 100.f);
    ents.addSprite(entityId, "PrototypeTiles.png", 96.f, 96.f, 32.f, 32.f);
    ents.add<Rigidbody>(entityId);
    ents.add<PlayerWalkInput>(entityId, 300.f);
    ents.add<Gravity>(entityId, 100.f, 200.f);
    ents.add<Jump>(entityId, 800.f);
    ents.add<Hitbox>(entityId, 32.f, 32.f);
    ents.add<Constrain>(entityId, 0.f, -200.f, 800.f, 520.f);
    // Creating tilemaps
    entityId = ents.createEntity(0.f, 0.f);
    ents.addTilemap(entityId, "testTilemap.png", "PrototypeTiles.png", 8.f, true);
    entityId = ents.createEntity(0.f, 0.f);
    ents.addTilemap(entityId, "testTilemap.png", "PrototypeTiles.png", 16.f, true);
    entityId = ents.createEntity(0.f, 0.f);
    ents.addTilemap(entityId, "testTilemap.png", "PrototypeTiles.png", 32.f, true);

    engine.run();
    // End program
    engine.close();
    return 0;
}
