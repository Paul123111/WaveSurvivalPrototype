#include "tilemapSystem.h"

#include "component/tilemap.h"

void TilemapSystem::render(World& world, SDL_Renderer* renderer) {
    auto* tilemaps = world.entities.getAll<Tilemap>();
    // TODO render Tilemaps
}
