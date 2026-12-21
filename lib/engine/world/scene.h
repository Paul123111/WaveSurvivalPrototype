#ifndef WAVESURVIVALPROTOTYPE_SCENE_H
#define WAVESURVIVALPROTOTYPE_SCENE_H

#include <string>
#include <vector>

#include "entityList.h"
#include "../system/inputManager.h"

// TODO maybe a way to serialise JSON or YAML files into a SceneContext
// just values for the engine level fields, such as transform, sprite etc

struct EntityManager;

using System = std::function<void(EntityManager& ents, const std::vector<ActionState>& actions, const float& dt)>;

struct EngineEntityData
{
    float x;
    float y;
    std::string texturePath;
    float textureRectX = 0.f;
    float textureRectY = 0.f;
    float textureRectW = 0.f;
    float textureRectH = 0.f;
};

struct InputBinding
{
    std::string key;
    int action;
};

struct SceneContext
{
    std::vector<std::string> textures; // no longer needed
    std::vector<EngineEntityData> entities; // no longer needed
    std::vector<System> systems;
    std::vector<InputBinding> bindings;
};

#endif //WAVESURVIVALPROTOTYPE_SCENE_H
