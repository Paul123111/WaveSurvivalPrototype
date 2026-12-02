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
#include "component/transform.h"
#include "system/moveSystem.h"

int main(int argc, char *argv[]) {
    // Create game engine
    Engine engine;

    // TODO encapsulate m_bindings/actions in engine
    // example of how the action binding system could work
    // none
    engine.m_actions.emplace_back();

    // jump
    engine.m_bindings[SDL_SCANCODE_W] = +Action::Jump;
    engine.m_bindings[SDL_SCANCODE_SPACE] = +Action::Jump;
    engine.m_bindings[SDL_SCANCODE_UP] = +Action::Jump;
    engine.m_actions.emplace_back();

    // moveLeft
    engine.m_bindings[SDL_SCANCODE_A] = +Action::MoveLeft;
    engine.m_bindings[SDL_SCANCODE_LEFT] = +Action::MoveLeft;
    engine.m_actions.emplace_back();

    // moveRight
    engine.m_bindings[SDL_SCANCODE_D] = +Action::MoveRight;
    engine.m_bindings[SDL_SCANCODE_RIGHT] = +Action::MoveRight;
    engine.m_actions.emplace_back();

    SceneContext testScene = SceneContext{
        {"PrototypeTiles.png", "02-potion.png"},
        {
        {100.f, 100.f, "PrototypeTiles.png", 96.f, 96.f, 32.f, 32.f},
        },
        {
            MoveSystem::jump,
            MoveSystem::move,
        }
    };

    engine.getWorld().entities.add<Rigidbody>(0);
    engine.getWorld().entities.add<PlayerWalkInput>(0, 300.f);
    engine.getWorld().entities.add<Gravity>(0, 100.f, 200.f);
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
