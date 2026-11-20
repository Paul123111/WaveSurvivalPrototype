#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <engine.h>

#include "component/collidable.h"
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

    SceneContext testScene = SceneContext{
        {"PrototypeTiles.png", "02-potion.png"},
        {
        {100.f, 100.f, "02-potion.png"},
        {200.f, 200.f, "PrototypeTiles.png"},
        {200.f, 250.f, "02-potion.png"},
        {0.f, 400.f, "PrototypeTiles.png"},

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
    engine.getWorld().entities.add<Hitbox>(0, 16.f, 16.f);
    engine.getWorld().entities.add<Constrain>(0, 0.f, -200.f, 800.f, 480.f);
    engine.getWorld().entities.add<Collidable>(0);

    engine.getWorld().entities.add<Collidable>(1);
    engine.getWorld().entities.add<Hitbox>(1, 128.f, 128.f);

    engine.getWorld().entities.add<Collidable>(3);
    engine.getWorld().entities.add<Hitbox>(3, 800.f, 128.f);

    // Setup and run game engine
    engine.start(testScene);
    engine.run();

    // End program
    engine.close();
    return 0;
}
