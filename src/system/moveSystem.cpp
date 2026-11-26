#include "moveSystem.h"
#include "../component/jump.h"
#include "../component/playerWalkInput.h"
#include "component/gravity.h"
#include "component/rigidbody.h"

void MoveSystem::move(World& world, KeyArray& keyPressed, float& dt) {
    auto* playerWalkInputVector = world.entities.getAll<PlayerWalkInput>();
    auto* rigidbodyVector = world.entities.getAll<Rigidbody>();
    const auto view = world.view<PlayerWalkInput, Rigidbody>();
    for (int id : view) {
        auto& playerWalkInput = world.get<PlayerWalkInput>(id);
        auto& rb = world.get<Rigidbody>(id);
        if (keyPressed[A]) {
            rb.xVelocity = -playerWalkInput.speed;
        } else if (keyPressed[D]) {
            rb.xVelocity = playerWalkInput.speed;
        } else {
            rb.xVelocity = 0.f;
        }
    }
}

void MoveSystem::jump(World& world, KeyArray& keyPressed, float& dt) {
    const auto view = world.view<Rigidbody, Jump>();
    for (int id : view) {
        auto& rb = world.get<Rigidbody>(id);
        auto& jump = world.get<Jump>(id);
        if (keyPressed[W]) {
            rb.yVelocity = -jump.yBurst;
        }
    }
}
