#include "moveSystem.h"

#include "../component/gravity.h"
#include "../component/jump.h"
#include "component/transform.h"
#include "../component/moveable.h"

// NOTE: example system for testing

void MoveSystem::move(World& world, KeyArray& keyPressed, float& dt) {
    auto* moveables = world.entities.getAll<Moveable>();

    if (moveables != nullptr) {
        for (int id : moveables->sparseSet.getDenseSet()) {
            float& xVelocity = moveables->getComponent(id).xVelocity;
            if (keyPressed[A]) {
                xVelocity = -300.f;
            } else if (keyPressed[D]) {
                xVelocity = 300.f;
            } else {
                xVelocity = 0.f;
            }
        }
    }
}

void MoveSystem::jump(World& world, KeyArray& keyPressed, float& dt) {
    auto* moveables = world.entities.getAll<Moveable>();
    auto* jumps = world.entities.getAll<Jump>();
    auto* gravityList = world.entities.getAll<Gravity>();
    if (jumps != nullptr) {
        for (int id : jumps->sparseSet.getDenseSet()) {
            float& yVelocity = moveables->getComponent(id).yVelocity;
            float& yBurst = jumps->getComponent(id).yBurst;
            if (keyPressed[W] && gravityList->getComponent(id).grounded) {
                yVelocity = -yBurst;
            }
        }
    }
}
