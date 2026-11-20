#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <engine.h>

#include "component/moveable.h"
#include "system/moveSystem.h"

int main(int argc, char *argv[]) {
    // Create game engine
    Engine engine;

    SceneContext testScene = SceneContext{
        {"PrototypeTiles.png", "02-potion.png"},
        {
        {100.f, 100.f, "PrototypeTiles.png"},
        {-64.f, 64.f, "PrototypeTiles.png"},
        {200.f, 250.f, "02-potion.png"}
        },
        {MoveSystem::move}
    };

    engine.getWorld().entities.add<Moveable>(0, 100.f, 100.f);

    // Setup and run game engine
    engine.start(testScene);
    engine.run();

    // End program
    engine.close();
    return 0;
}
