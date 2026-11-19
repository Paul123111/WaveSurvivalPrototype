#ifndef WAVESURVIVALPROTOTYPE_SCENE_H
#define WAVESURVIVALPROTOTYPE_SCENE_H

#include <string>
#include <vector>

// TODO maybe a way to serialise JSON or YAML files into a SceneContext
// just values for the engine level fields, such as transform, sprite etc

struct EngineEntityData
{
    float x;
    float y;
    std::string texturePath;
};

struct SceneContext
{
    std::vector<std::string> textures;
    std::vector<EngineEntityData> entities;
};

#endif //WAVESURVIVALPROTOTYPE_SCENE_H
