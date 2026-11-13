#include "scene.h"

#include "systemRenderer.h"

void Scene::initScene(TextureManager& textureManager) {
    // test image 1
    int myTextureId = textureManager.loadTextureFromFile("PrototypeTiles.png");
    SDL_Texture* myTexture = textureManager.getTexture(myTextureId);
    m_transforms.addComponent(0, {.x = 128, .y = 64});
    m_sprites.addComponent(0, {.textureId = myTextureId, .width = myTexture->w, .height = myTexture->h});

    // test image 2
    int myTextureId2 = textureManager.loadTextureFromFile("02-potion.png");
    SDL_Texture* myTexture2 = textureManager.getTexture(myTextureId2);
    m_transforms.addComponent(1, {.x = -8, .y = 200});
    m_sprites.addComponent(1, {.textureId = myTextureId2, .width = myTexture2->w, .height = myTexture2->h});

    // test image 3
    m_transforms.addComponent(2, {.x = 400, .y = 230});
    m_sprites.addComponent(2, {.textureId = myTextureId2, .width = myTexture2->w, .height = myTexture2->h});
}
