#ifndef WAVESURVIVALPROTOTYPE_ENTITY_H
#define WAVESURVIVALPROTOTYPE_ENTITY_H

#include "component.h"
#include <vector>

class Entity
{
private:
    std::vector<Component*> components;
public:
    void update();
    void render();
};


#endif //WAVESURVIVALPROTOTYPE_ENTITY_H
