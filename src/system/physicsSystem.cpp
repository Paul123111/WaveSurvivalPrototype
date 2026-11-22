#include "physicsSystem.h"
#include <algorithm>
#include <cmath>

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

void PhysicsSystem::checkTilemapCollision(World& world, KeyArray& keyPressed, float& dt) {
    auto tilemaps = world.entities.getAll<Tilemap>();
    auto* transforms = world.entities.getAll<Transform>();
    auto* hitboxes = world.entities.getAll<Hitbox>();
    auto* gravityList = world.entities.getAll<Gravity>();
    auto* moveable = world.entities.getAll<Moveable>();

    for (int id : tilemaps->sparseSet.getDenseSet()) {
        auto tilemap = tilemaps->getComponent(id);
        auto tilemapData = world.tilemapDataManager.get(tilemap.tilemapId);
        if (!tilemap.collision) continue;
        for (int id2 : gravityList->sparseSet.getDenseSet()) {
            Transform& t = transforms->getComponent(id2);
            Hitbox& h = hitboxes->getComponent(id2);
            Moveable& m = moveable->getComponent(id2);

            int xTile = std::floor(t.x/tilemap.tileSize);
            int yTile = std::floor(t.y/tilemap.tileSize);
            int w = tilemapData.width;
            int tileIndex = xTile + (yTile * w);
            std::vector<int> tileIndexes = getTilesInRadius(tileIndex, w, std::ceil(h.width/tilemap.tileSize));

            for (int i : tileIndexes) {
                if (checkTile(tilemapData.tiles, i) == -1) continue;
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

    if (right > otherLeft &&
        left < otherRight &&
        top < otherBottom &&
        bottom > otherTop) {
        float overlapX = std::min(t.x + h.width, otherT.x + otherH.width) - std::max(t.x, otherT.x);
        float overlapY = std::min(t.y + h.height, otherT.y + otherH.height) - std::max(t.y, otherT.y);
        if (overlapX < overlapY*2) {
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
    if (moveables != nullptr) {
        for (int id : moveables->sparseSet.getDenseSet()) {
            float& x = transforms->getComponent(id).x;
            float& y = transforms->getComponent(id).y;
            float& xVelocity = moveables->getComponent(id).xVelocity;
            float& yVelocity = moveables->getComponent(id).yVelocity;
            x += xVelocity * dt;
            y += yVelocity * dt;
        }
    }
}

std::vector<int> PhysicsSystem::getTilesInRadius(int index, int w, int radius) {
    std::vector<int> tileIndices;
    int currentIndex = index-(w*radius)-radius;
    for(int i = 0; i < radius*2+1; i++) {
        for (int j = 0; j < radius*2+1; j++) {
            tileIndices.push_back(currentIndex);
            // std::cout << tileIndices.back() << " ";
            currentIndex++;
        }
        currentIndex += w;
        currentIndex -= radius*2+1;
    }
    return tileIndices;
}
