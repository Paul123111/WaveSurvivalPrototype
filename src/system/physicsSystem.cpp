#include "physicsSystem.h"

#include "../component/constrain.h"
#include "../component/gravity.h"
#include "../component/moveable.h"
#include "component/transform.h"

void PhysicsSystem::gravity(World& world, KeyArray& keyPressed, float& dt) {
    auto* moveables = world.entities.getAll<Moveable>();
    auto* gravityList = world.entities.getAll<Gravity>();
    if (gravityList != nullptr) {
        for (int id : gravityList->sparseSet.getDenseSet()) {
            // float& xVelocity = moveables->getComponent(id).xVelocity;
            float& yVelocity = moveables->getComponent(id).yVelocity;
            float& acceleration = gravityList->getComponent(id).acceleration;
            float& terminalVelocity = gravityList->getComponent(id).terminalVelocity;

            yVelocity += acceleration * 10.f * dt;
            if (yVelocity > terminalVelocity * 10.f) {
                yVelocity = terminalVelocity;
            }
        }
    }
}

void PhysicsSystem::constrain(World& world, KeyArray& keyPressed, float& dt) {
    auto* transforms = world.entities.getAll<Transform>();
    auto* constrains = world.entities.getAll<Constrain>();
    if (constrains != nullptr) {
        for (int id : constrains->sparseSet.getDenseSet()) {
            float& x = transforms->getComponent(id).x;
            float& y = transforms->getComponent(id).y;
            float& minX = constrains->getComponent(id).minX;
            float& minY = constrains->getComponent(id).minY;
            float& maxX = constrains->getComponent(id).maxX;
            float& maxY = constrains->getComponent(id).maxY;

            if (x > maxX) x = maxX;
            if (y > maxY) y = maxY;
            if (x < minX) x = minX;
            if (y < minY) y = minY;
        }
    }

}
