#include "moveSystem.h"

#include "../component/collidable.h"
#include "../component/jump.h"
#include "component/transform.h"
#include "../component/moveable.h"

// NOTE: example system for testing

void MoveSystem::move(World& world, KeyArray& keyPressed, float& dt) {
    auto* transforms = world.entities.getAll<Transform>();
    auto* moveables = world.entities.getAll<Moveable>();

    if (moveables != nullptr) {
        for (int id : moveables->sparseSet.getDenseSet()) {
            float& x = transforms->getComponent(id).x;
            float& y = transforms->getComponent(id).y;
            float& xVelocity = moveables->getComponent(id).xVelocity;
            float& yVelocity = moveables->getComponent(id).yVelocity;
            // x += xVelocity * dt;
            y += yVelocity * dt;
            // if (keyPressed[W]) {
            //     y -= yVelocity * dt;
            // }
            if (keyPressed[A]) {
                x -= xVelocity * dt;
            }
            // if (keyPressed[S]) {
            //     y += yVelocity * dt;
            // }
            if (keyPressed[D]) {
                x += xVelocity * dt;
            }
        }
    }
}

void MoveSystem::jump(World& world, KeyArray& keyPressed, float& dt) {
    auto* moveables = world.entities.getAll<Moveable>();
    auto* jumps = world.entities.getAll<Jump>();
    auto* collidables = world.entities.getAll<Collidable>();
    if (jumps != nullptr) {
        for (int id : jumps->sparseSet.getDenseSet()) {
            float& yVelocity = moveables->getComponent(id).yVelocity;
            float& yBurst = jumps->getComponent(id).yBurst;
            if (keyPressed[W] && collidables->getComponent(id).grounded) {
                yVelocity = -yBurst;
            }
        }
    }
}
