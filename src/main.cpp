#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <engine.h>

#include "scene/testScene.h"
#include "system/physics.h"

int main(int argc, char *argv[]) {
    // Create game engine
    Engine engine;
    // Setup and run game engine
    engine.start();
    engine.loadScene(TestScene::testScene);
    engine.run();
    // End program
    engine.close();
    return 0;
}
