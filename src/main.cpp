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

    float groundY = 480.f-32.f;

    // TODO tilemap to stop needing to write stuff like this
    // probably have a tilemap component and a tilemapCollision component
    // will probably write in such a way that each entity only checks the closest few tiles
    // so that time complexity does not scale with total number of tiles in map

    SceneContext testScene = SceneContext{
        {"PrototypeTiles.png", "02-potion.png"},
        {
        {100.f, 100.f, "PrototypeTiles.png", 96.f, 96.f, 32.f, 32.f},
        {200.f, 200.f, "PrototypeTiles.png"},
        {0.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*1.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*2.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*3.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*4.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*5.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*6.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*7.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*8.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*9.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*10.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*11.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*12.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*13.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*14.f, groundY, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*15.f, groundY-32.f*1.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*16.f, groundY-32.f*2.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*17.f, groundY-32.f*3.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*18.f, groundY-32.f*4.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*19.f, groundY-32.f*5.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*20.f, groundY-32.f*6.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*21.f, groundY-32.f*7.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*22.f, groundY-32.f*8.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*23.f, groundY-32.f*8.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        {32.f*24.f, groundY-32.f*8.f, "PrototypeTiles.png",  32.f, 32.f, 32.f, 32.f},
        },
        {
            PhysicsSystem::gravity,
            MoveSystem::jump,
            MoveSystem::move,
            PhysicsSystem::checkCollision,
            PhysicsSystem::constrain,
        }
    };

    engine.getWorld().entities.add<Moveable>(0, 300.f, 0.f);
    engine.getWorld().entities.add<Gravity>(0, 100.f, 200.f);
    engine.getWorld().entities.add<Jump>(0, 800.f);
    engine.getWorld().entities.add<Hitbox>(0, 32.f, 32.f);
    engine.getWorld().entities.add<Constrain>(0, 0.f, -200.f, 800.f, 480.f);

    engine.getWorld().entities.add<Hitbox>(1, 128.f, 128.f);
    engine.getWorld().entities.add<Hitbox>(2, 800.f, 128.f);
    engine.getWorld().entities.add<Hitbox>(17, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(18, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(19, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(20, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(21, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(22, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(23, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(24, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(25, 32.f, 32.f);
    engine.getWorld().entities.add<Hitbox>(26, 32.f, 32.f);

    // Setup and run game engine
    engine.start(testScene);
    engine.run();

    // End program
    engine.close();
    return 0;
}
