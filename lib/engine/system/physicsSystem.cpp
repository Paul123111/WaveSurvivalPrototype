#include "physicsSystem.h"
#include <algorithm>
#include <cmath>
#include "component/constrain.h"
#include "component/gravity.h"

void PhysicsSystem::physicsTick(World& world, const std::vector<ActionState>& actions, const float& dt) {
    const auto view = world.view<Transform, Rigidbody>();
    for (int id : view) {
        auto& t = world.get<Transform>(id);
        auto& rb = world.get<Rigidbody>(id);
        t.x += rb.xVelocity * dt;
        t.y += rb.yVelocity * dt;
    }
}

void PhysicsSystem::gravity(World& world, const std::vector<ActionState>& actions, const float& dt) {
    const auto view = world.view<Rigidbody, Gravity>();
    for (int id : view) {
        auto& rb = world.get<Rigidbody>(id);
        auto& g = world.get<Gravity>(id);
        // TODO make unit of velocity so that velocity doesnt have to be in the hundreds for everything
        rb.yVelocity += g.acceleration * 10.f * dt;
        if (rb.yVelocity > g.terminalVelocity * 10.f) {
            rb.yVelocity = g.terminalVelocity;
        }
    }
}

void PhysicsSystem::constrain(World& world, const std::vector<ActionState>& actions, const float& dt) {
    const auto view = world.view<Transform, Hitbox, Constrain>();
    for (int id : view) {
        auto& t = world.get<Transform>(id);
        auto& c = world.get<Constrain>(id);
        auto& h = world.get<Hitbox>(id);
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
