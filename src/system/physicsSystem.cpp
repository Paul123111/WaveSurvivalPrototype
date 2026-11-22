#include "physicsSystem.h"
#include <algorithm>
#include <cmath>
#include "../component/constrain.h"
#include "../component/gravity.h"
#include "../component/hitbox.h"
#include "../component/moveable.h"
#include "component/transform.h"

void PhysicsSystem::gravity(World& world, KeyArray& keyPressed, float& dt) {
    auto* moveableVector = world.entities.getAll<Moveable>();
    auto* gravityVector = world.entities.getAll<Gravity>();

    if (gravityVector == nullptr) return;
    for (const int& gravityId : gravityVector->getIds()) {
        auto& m = moveableVector->get(gravityId);
        auto& g = gravityVector->get(gravityId);
        // TODO make unit of velocity so that velocity doesnt have to be in the hundreds for everything
        m.yVelocity += g.acceleration * 10.f * dt;
        if (m.yVelocity > g.terminalVelocity * 10.f) {
            m.yVelocity = g.terminalVelocity;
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

void PhysicsSystem::checkTilemapCollision(World& world, KeyArray& keyPressed, float& dt) {
    auto tilemapVector = world.entities.getAll<Tilemap>();
    auto* transformVector = world.entities.getAll<Transform>();
    auto* hitboxVector = world.entities.getAll<Hitbox>();
    auto* gravityVector = world.entities.getAll<Gravity>();
    auto* moveableVector = world.entities.getAll<Moveable>();

    if (tilemapVector == nullptr) return;
    for (int tilemapId : tilemapVector->getIds()) {
        auto& tilemap = tilemapVector->get(tilemapId);
        auto& tilemapData = world.tilemapDataManager.get(tilemap.tilemapDataId);

        if (!tilemap.collision) continue;
        for (int gravityId : gravityVector->getIds()) {
            Transform& t = transformVector->get(gravityId);
            Hitbox& h = hitboxVector->get(gravityId);
            Moveable& m = moveableVector->get(gravityId);

            const int w = tilemapData.width;
            const int tileIndex = positionToTileIndex(t, tilemap, w);
            // radius is increased if entity hitbox is larger than tileSize
            const int radius = std::max(static_cast<int>(std::ceil(h.width/tilemap.tileSize)),
                static_cast<int>(std::ceil(h.height/tilemap.tileSize)));
            std::vector<int> tileIndexes = getTilesInRadius(tileIndex, w, radius);

            for (int i : tileIndexes) {
                // check if tile not empty
                if (checkTile(tilemapData.tiles, i) == -1) continue;
                // handle collision
                auto otherH = Hitbox{tilemap.tileSize, tilemap.tileSize};
                auto otherT = Transform{static_cast<float>(i%w)*tilemap.tileSize, static_cast<float>(std::floor(i/w))*tilemap.tileSize};
                checkHitboxCollision(t, h, otherT, otherH, m);
            }
        }
    }
}

int PhysicsSystem::checkTile(std::vector<int> tiles, int index) {
    if (index >= 0 && index < tiles.size()) {
        return tiles[index];
    }
    return -1;
}

void PhysicsSystem::checkHitboxCollision(Transform& t, Hitbox& h, Transform& otherT, Hitbox& otherH, Moveable& m) {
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

void PhysicsSystem::physicsTick(World& world, KeyArray& keyPressed, float& dt) {
    auto* transforms = world.entities.getAll<Transform>();
    auto* moveables = world.entities.getAll<Moveable>();

    if (moveables == nullptr) return;
    for (int id : moveables->getIds()) {
        auto& t = transforms->get(id);
        auto& m = moveables->get(id);
        t.x += m.xVelocity * dt;
        t.y += m.yVelocity * dt;
    }
}

std::vector<int> PhysicsSystem::getTilesInRadius(int index, int w, int radius) {
    std::vector<int> tileIndices;
    int currentIndex = index-(w*radius)-radius;
    for(int i = 0; i < radius*2+1; i++) {
        for (int j = 0; j < radius*2+1; j++) {
            tileIndices.push_back(currentIndex);
            currentIndex++;
        }
        currentIndex += w;
        currentIndex -= radius*2+1;
    }
    return tileIndices;
}

int PhysicsSystem::positionToTileIndex(Transform& t, Tilemap& tilemap, int w) {
    int xTile = std::floor(t.x/tilemap.tileSize);
    int yTile = std::floor(t.y/tilemap.tileSize);
    return xTile + (yTile * w);
}
