#include "moveSystem.h"
#include "../component/jump.h"
#include "../component/playerWalkInput.h"
#include "component/gravity.h"
#include "component/rigidbody.h"

void MoveSystem::move(World& world, KeyArray& keyPressed, float& dt) {
    auto* playerWalkInputVector = world.entities.getAll<PlayerWalkInput>();
    auto* rigidbodyVector = world.entities.getAll<Rigidbody>();

    if (playerWalkInputVector == nullptr) return;
    for (int id : playerWalkInputVector->sparseSet.getDenseSet()) {
        auto& playerWalkInput = playerWalkInputVector->get(id);
        auto& rb = rigidbodyVector->get(id);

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
    auto* rigidbodyVector = world.entities.getAll<Rigidbody>();
    auto* jumps = world.entities.getAll<Jump>();
    auto* gravityList = world.entities.getAll<Gravity>();
    if (jumps != nullptr) {
        for (int id : jumps->sparseSet.getDenseSet()) {
            float& yVelocity = rigidbodyVector->get(id).yVelocity;
            float& yBurst = jumps->get(id).yBurst;
            if (keyPressed[W]) {
                yVelocity = -yBurst;
            }
        }
    }
}
