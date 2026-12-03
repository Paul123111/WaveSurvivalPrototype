#include "moveSystem.h"

#include <sys/stat.h>

#include "../action.h"
#include "../component/jump.h"
#include "../component/playerWalkInput.h"
#include "component/gravity.h"
#include "component/rigidbody.h"

void MoveSystem::move(World& world, const std::vector<ActionState>& actions, const float& dt) {
    const auto view = world.view<PlayerWalkInput, Rigidbody>();
    for (int id : view) {
        auto& playerWalkInput = world.get<PlayerWalkInput>(id);
        auto& rb = world.get<Rigidbody>(id);
        float currentVelocity = 0.f;
        if (actions[+Action::MoveLeft].held) {
            currentVelocity -= playerWalkInput.speed;
        }
        if (actions[+Action::MoveRight].held) {
            currentVelocity += playerWalkInput.speed;
        }
        rb.xVelocity = currentVelocity;
    }
}

void MoveSystem::jump(World& world, const std::vector<ActionState>& actions, const float& dt) {
    const auto view = world.view<Rigidbody, Jump>();
    for (int id : view) {
        auto& rb = world.get<Rigidbody>(id);
        auto& jump = world.get<Jump>(id);
        if (actions[+Action::Jump].pressed) {
            rb.yVelocity = -jump.yBurst;
        }
    }
}
