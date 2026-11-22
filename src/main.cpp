#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <engine.h>

#include "component/constrain.h"
#include "component/gravity.h"
#include "component/hitbox.h"
#include "component/jump.h"
#include "component/moveable.h"
#include "system/moveSystem.h"
#include "system/physicsSystem.h"

int main(int argc, char *argv[]) {
    // Create game engine
    Engine engine;

    // TODO tilemap to stop needing to write stuff like this
    // probably have a tilemap component and a tilemapCollision component
    // will probably write in such a way that each entity only checks the closest few tiles
    // so that time complexity does not scale with total number of tiles in map

    SceneContext testScene = SceneContext{
        {"PrototypeTiles.png", "02-potion.png"},
        {
        {100.f, 100.f, "PrototypeTiles.png", 96.f, 96.f, 32.f, 32.f},
        },
        {
            PhysicsSystem::gravity,
            MoveSystem::jump,
            MoveSystem::move,
            PhysicsSystem::physicsTick,
            PhysicsSystem::checkTilemapCollision,
            PhysicsSystem::constrain,
        }
    };

    engine.getWorld().entities.add<Moveable>(0, 300.f, 0.f);
    engine.getWorld().entities.add<Gravity>(0, 100.f, 200.f, true);
    engine.getWorld().entities.add<Jump>(0, 800.f);
    engine.getWorld().entities.add<Hitbox>(0, 32.f, 32.f);
    engine.getWorld().entities.add<Constrain>(0, 0.f, -200.f, 800.f, 520.f);

    // Setup and run game engine
    engine.start(testScene);
    engine.getWorld().createTilemapEntity(8, "testTilemap.png", "PrototypeTiles.png", true);
    engine.getWorld().createTilemapEntity(16, "testTilemap.png", "PrototypeTiles.png", true);
    engine.getWorld().createTilemapEntity(32, "testTilemap.png", "PrototypeTiles.png", true);

    engine.run();

    // End program
    engine.close();
    return 0;
}
