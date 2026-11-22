#include "tilemapSystem.h"

#include <cmath>

#include "physicsSystem.h"
#include "component/gravity.h"
#include "component/hitbox.h"
#include "component/rigidbody.h"
#include "component/tilemap.h"
#include "SDL3/SDL_log.h"

void TilemapSystem::render(World& world, SDL_Renderer* renderer) {
    auto* tilemaps = world.entities.getAll<Tilemap>();
    for (int id : tilemaps->sparseSet.getDenseSet()) {
        auto tilemap = tilemaps->get(id);
        auto* texture = world.textures.get(tilemap.textureId);
        auto tilemapData = world.tilemapDataManager.get(tilemap.tilemapDataId);

        for (int i = 0; i < tilemapData.tiles.size(); i++) {
            if (tilemapData.tiles[i] != -1) {
                SDL_FRect srcRect = {
                    tilemap.tileSize*tilemapData.tiles[i],
                    0,
                    tilemap.tileSize,
                    tilemap.tileSize
                };

                SDL_FRect dstRect {
                    (i%tilemapData.width)*tilemap.tileSize,
                    static_cast<float>(std::floor(i/tilemapData.width))*tilemap.tileSize,
                    srcRect.w,
                    srcRect.h
                };

                // TODO batch texture calls together rather than rendering each tile separately
                if (!SDL_RenderTexture(renderer, texture, &srcRect, &dstRect)) {
                    SDL_Log("RenderTexture failed: %s", SDL_GetError());
                }
            }
        }
    }
}

int TilemapSystem::checkTile(std::vector<int> tiles, int index) {
    if (index >= 0 && index < tiles.size()) {
        return tiles[index];
    }
    return -1;
}

std::vector<int> TilemapSystem::getTilesInRadius(int index, int w, int radius) {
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

int TilemapSystem::positionToTileIndex(Transform& t, Tilemap& tilemap, int w) {
    int xTile = std::floor(t.x/tilemap.tileSize);
    int yTile = std::floor(t.y/tilemap.tileSize);
    return xTile + (yTile * w);
}

void TilemapSystem::checkTilemapCollision(World& world, KeyArray& keyPressed, float& dt) {
    auto tilemapVector = world.entities.getAll<Tilemap>();
    auto* transformVector = world.entities.getAll<Transform>();
    auto* hitboxVector = world.entities.getAll<Hitbox>();
    auto* gravityVector = world.entities.getAll<Gravity>();
    auto* rigidBodyVector = world.entities.getAll<Rigidbody>();

    if (tilemapVector == nullptr) return;
    for (int tilemapId : tilemapVector->getIds()) {
        auto& tilemap = tilemapVector->get(tilemapId);
        auto& tilemapData = world.tilemapDataManager.get(tilemap.tilemapDataId);

        if (!tilemap.collision) continue;
        for (int gravityId : gravityVector->getIds()) {
            Transform& t = transformVector->get(gravityId);
            Hitbox& h = hitboxVector->get(gravityId);
            Rigidbody& rb = rigidBodyVector->get(gravityId);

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
                PhysicsSystem::checkHitboxCollision(t, h, otherT, otherH, rb);
            }
        }
    }
}
