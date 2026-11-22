#include "physicsSystem.h"
#include <algorithm>
#include <cmath>
#include "component/constrain.h"
#include "component/gravity.h"

void PhysicsSystem::physicsTick(World& world, KeyArray& keyPressed, float& dt) {
    auto* transformVector = world.entities.getAll<Transform>();
    auto* rigidbodyVector = world.entities.getAll<Rigidbody>();
    if (rigidbodyVector == nullptr) return;
    for (int id : rigidbodyVector->getIds()) {
        auto& t = transformVector->get(id);
        auto& rb = rigidbodyVector->get(id);
        t.x += rb.xVelocity * dt;
        t.y += rb.yVelocity * dt;
    }
}

void PhysicsSystem::gravity(World& world, KeyArray& keyPressed, float& dt) {
    auto* rigidbodyVector = world.entities.getAll<Rigidbody>();
    auto* gravityVector = world.entities.getAll<Gravity>();

    if (gravityVector == nullptr) return;
    for (int id : gravityVector->getIds()) {
        auto& rb = rigidbodyVector->get(id);
        auto& g = gravityVector->get(id);
        // TODO make unit of velocity so that velocity doesnt have to be in the hundreds for everything
        rb.yVelocity += g.acceleration * 10.f * dt;
        if (rb.yVelocity > g.terminalVelocity * 10.f) {
            rb.yVelocity = g.terminalVelocity;
        }
    }
}

void PhysicsSystem::constrain(World& world, KeyArray& keyPressed, float& dt) {
    auto* transformVector = world.entities.getAll<Transform>();
    auto* hitboxVector = world.entities.getAll<Hitbox>();
    auto* constrainVector = world.entities.getAll<Constrain>();

    if (constrainVector == nullptr) return;
    for (int constrainId : constrainVector->getIds()) {
        auto& t = transformVector->get(constrainId);
        auto& c = constrainVector->get(constrainId);
        auto& h = hitboxVector->get(constrainId);
        // left
        if (t.x < c.minX) {
            t.x = c.minX;
        }
        // right
        if (t.x > c.maxX - h.width) {
            t.x = c.maxX - h.width;
        }
        // top
        if (t.y < c.minY) {
            t.y = c.minY;
        }
        // bottom
        if (t.y > c.maxY - h.height) {
            t.y = c.maxY - h.height;
        }
    }
}

void PhysicsSystem::checkHitboxCollision(Transform& t, Hitbox& h, Transform& otherT, Hitbox& otherH, Rigidbody& m) {
    float top = t.y;
    float bottom = t.y + h.height;
    float left = t.x;
    float right = t.x + h.width;
    float otherTop = otherT.y;
    float otherBottom = otherT.y + otherH.height;
    float otherLeft = otherT.x;
    float otherRight = otherT.x + otherH.width;

    // check hitbox of entity is inside hitbox of other
    if (right > otherLeft &&
        left < otherRight &&
        top < otherBottom &&
        bottom > otherTop) {
        // push out entity from other
        float overlapX = std::min(right, otherRight) - std::max(left, otherLeft);
        float overlapY = std::min(bottom, otherBottom) - std::max(top, otherTop);
        if (overlapX < overlapY) {
            t.x -= (t.x < otherT.x) ? overlapX : -overlapX;
            m.xVelocity -= (t.x < otherT.x) ? std::abs(m.xVelocity/4) : -std::abs(m.xVelocity/4);
        } else {
            t.y -= (t.y < otherT.y) ? overlapY : -overlapY;
            m.yVelocity -= (t.y < otherT.y) ? std::abs(m.yVelocity/4) : -std::abs(m.yVelocity/4);
        }
    }
}
