#include "physicsSystem.h"
#include <algorithm>
#include "../component/collidable.h"
#include "../component/constrain.h"
#include "../component/gravity.h"
#include "../component/hitbox.h"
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
    auto* hitboxes = world.entities.getAll<Hitbox>();
    auto* constrains = world.entities.getAll<Constrain>();
    if (constrains != nullptr) {
        for (int id : constrains->sparseSet.getDenseSet()) {
            float& x = transforms->getComponent(id).x;
            float& y = transforms->getComponent(id).y;

            float& minX = constrains->getComponent(id).minX;
            float& minY = constrains->getComponent(id).minY;
            float& maxX = constrains->getComponent(id).maxX;
            float& maxY = constrains->getComponent(id).maxY;

            float& width = hitboxes->getComponent(id).width;
            float& height = hitboxes->getComponent(id).height;

            if (x > maxX-width) x = maxX-width;
            if (y > maxY-height) y = maxY-height;
            if (x < minX) x = minX;
            if (y < minY) y = minY;
        }
    }
}

void PhysicsSystem::checkCollision(World& world, KeyArray& keyPressed, float& dt) {
    auto* transforms = world.entities.getAll<Transform>();
    auto* hitboxes = world.entities.getAll<Hitbox>();
    auto* collidables = world.entities.getAll<Collidable>();
    if (collidables != nullptr) {
        for (int id : collidables->sparseSet.getDenseSet()) {
            Transform& t = transforms->getComponent(id);
            Hitbox& h = hitboxes->getComponent(id);
            Collidable& collidable = collidables->getComponent(id);
            collidable.grounded = false;
            float top = t.y;
            float bottom = t.y + h.height;
            float left = t.x;
            float right = t.x + h.width;
            for (int id2 : hitboxes->sparseSet.getDenseSet()) {
                if (id == id2) continue;
                Hitbox& otherH = hitboxes->getComponent(id2);
                Transform& otherT = transforms->getComponent(id2);
                float otherTop = otherT.y;
                float otherBottom = otherT.y + otherH.height;
                float otherLeft = otherT.x;
                float otherRight = otherT.x + otherH.width;
                if (right > otherLeft &&
                    left < otherRight &&
                    top < otherBottom &&
                    bottom > otherTop) {
                    float topDistance = otherBottom - top;
                    float bottomDistance = -(otherTop - bottom);
                    float leftDistance = otherRight - left;
                    float rightDistance = -(otherLeft - right);

                    if (topDistance <= 0) topDistance = 10000.f;
                    if (bottomDistance <= 0) bottomDistance = 10000.f;
                    if (leftDistance <= 0) leftDistance = 10000.f;
                    if (rightDistance <= 0) rightDistance = 10000.f;

                    float closestEdge = std::min({topDistance, bottomDistance, leftDistance, rightDistance});
                    if (closestEdge == topDistance) {
                        t.y = otherBottom;
                    } else if (closestEdge == bottomDistance) {
                        t.y = otherT.y - h.height;
                        collidable.grounded = true;
                    } else if (closestEdge == leftDistance) {
                        t.x = otherRight;
                    } else if (closestEdge == rightDistance) {
                        t.x = otherT.x - h.width;
                    }
                }
            }
        }
    }

}
