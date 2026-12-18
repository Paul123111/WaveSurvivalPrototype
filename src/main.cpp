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
    auto& ents = engine.ents();
    ents.add<Transform>(0, 100.f, 100.f);
    int textureId = engine.textures().getId("PrototypeTiles.png");
    ents.add<Sprite>(0, textureId, 96.f, 96.f, 32.f, 32.f);
    ents.add<Transform>(0, 100.f, 100.f);
    ents.add<Rigidbody>(0);
    ents.add<PlayerWalkInput>(0, 300.f);
    ents.add<Gravity>(0, 100.f, 200.f);
    ents.add<Jump>(0, 800.f);
    ents.add<Hitbox>(0, 32.f, 32.f);
    ents.add<Constrain>(0, 0.f, -200.f, 800.f, 520.f);

    // ents.addEntity<Transform>(1, 0.f, 0.f)
    int tilemapDataId = engine.tilemaps().load("testTilemap.png");
    ents.add<Tilemap>(1, 8.f, tilemapDataId, textureId, true);
    ents.add<Tilemap>(2, 16.f, tilemapDataId, textureId, true);
    ents.add<Tilemap>(3, 32.f, tilemapDataId, textureId, true);
    engine.run();

    // End program
    engine.close();
    return 0;
}
