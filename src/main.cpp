#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <engine.h>

#include "scene/scene.h"
#include "system/physics.h"

int main(int argc, char *argv[]) {
    // Create game engine
    Engine engine;
    // Setup and run game engine
    engine.start(Scene::testScene);
    engine.run();
    // End program
    engine.close();
    return 0;
}
