#include "moveSystem.h"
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
            if (keyPressed[W]) {
                y -= yVelocity * dt;
            }
            if (keyPressed[A]) {
                x -= xVelocity * dt;
            }
            if (keyPressed[S]) {
                y += yVelocity * dt;
            }
            if (keyPressed[D]) {
                x += xVelocity * dt;
            }
        }
    }
}
