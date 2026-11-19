#include "moveSystem.h"
#include "component/transform.h"
#include "../component/moveable.h"

// NOTE: example system for testing

void MoveSystem::move(World& world, KeyArray& keyPressed) {
    auto* transforms = world.entities.getAll<Transform>();
    auto* moveables = world.entities.getAll<Moveable>();
    if (moveables != nullptr) {
        for (int id : moveables->sparseSet.getDenseSet()) {
            float& x = transforms->getComponent(id).x;
            float& y = transforms->getComponent(id).y;
            float& xVelocity = moveables->getComponent(id).xVelocity;
            float& yVelocity = moveables->getComponent(id).yVelocity;
            if (keyPressed[W]) {
                y -= yVelocity;
            }
            if (keyPressed[A]) {
                x -= xVelocity;
            }
            if (keyPressed[S]) {
                y += yVelocity;
            }
            if (keyPressed[D]) {
                x += xVelocity;
            }
        }
    }
}
