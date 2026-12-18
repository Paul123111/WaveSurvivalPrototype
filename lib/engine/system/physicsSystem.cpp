#include "physicsSystem.h"
#include <algorithm>
#include <cmath>

#include "tilemapSystem.h"
#include "component/constrain.h"
#include "component/gravity.h"

void PhysicsSystem::physicsTick(EntityManager& ents, const float& dt) {
    const auto view = ents.view<Transform, Rigidbody>();
    for (int id : view) {
        auto& t = ents.get<Transform>(id);
        auto& rb = ents.get<Rigidbody>(id);
        t.x += rb.xVelocity * dt;
        t.y += rb.yVelocity * dt;
    }
}

void PhysicsSystem::gravity(EntityManager& ents, const float& dt) {
    const auto view = ents.view<Rigidbody, Gravity>();
    for (int id : view) {
        auto& rb = ents.get<Rigidbody>(id);
        auto& g = ents.get<Gravity>(id);
        // TODO make unit of velocity so that velocity doesnt have to be in the hundreds for everything
        rb.yVelocity += g.acceleration * 10.f * dt;
        if (rb.yVelocity > g.terminalVelocity * 10.f) {
            rb.yVelocity = g.terminalVelocity;
        }
    }
}

void PhysicsSystem::constrain(EntityManager& ents) {
    const auto view = ents.view<Transform, Hitbox, Constrain>();
    for (int id : view) {
        auto& t = ents.get<Transform>(id);
        auto& c = ents.get<Constrain>(id);
        auto& h = ents.get<Hitbox>(id);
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

void PhysicsSystem::checkTilemapCollision(EntityManager& ents, TilemapDataManager& tilemaps) {
    const auto tilemapView = ents.view<Tilemap>();
    const auto view = ents.view<Transform, Hitbox, Gravity, Rigidbody>();
    for (int tilemapId : tilemapView) {
        auto& tilemap = ents.get<Tilemap>(tilemapId);
        auto& tilemapData = tilemaps.get(tilemap.tilemapDataId);
        if (!tilemap.collision) continue;
        for (int id : view) {
            auto& t = ents.get<Transform>(id);
            auto& h = ents.get<Hitbox>(id);
            auto& rb = ents.get<Rigidbody>(id);

            const int w = tilemapData.width;
            const int tileIndex = TilemapSystem::positionToTileIndex(t, tilemap, w);
            // radius is increased if entity hitbox is larger than tileSize
            const int radius = std::max(static_cast<int>(std::ceil(h.width/tilemap.tileSize)),
                static_cast<int>(std::ceil(h.height/tilemap.tileSize)));
            std::vector<int> tileIndexes = TilemapSystem::getTilesInRadius(tileIndex, w, radius);

            for (int i : tileIndexes) {
                // check if tile not empty
                if (TilemapSystem::checkTile(tilemapData.tiles, i) == -1) continue;
                // handle collision
                auto otherH = Hitbox{tilemap.tileSize, tilemap.tileSize};
                auto otherT = Transform{static_cast<float>(i%w)*tilemap.tileSize, static_cast<float>(std::floor(i/w))*tilemap.tileSize};
                checkHitboxCollision(t, h, otherT, otherH, rb);
            }
        }
    }
}
