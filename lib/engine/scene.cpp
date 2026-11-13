#include "scene.h"

void Scene::initScene(TextureManager& textureManager) {
    // test image 1
    auto* myTexture = textureManager.loadTextureFromFile("res/img/PrototypeTiles.png");
    m_transforms.addComponent(0, {.x = 128, .y = 64});
    m_sprites.addComponent(0, {.texture = myTexture, .width = myTexture->w, .height = myTexture->h});

    // test image 2
    auto* myTexture2 = textureManager.loadTextureFromFile("res/img/02-potion.png");
    m_transforms.addComponent(1, {.x = -8, .y = 200});
    m_sprites.addComponent(1, {.texture = myTexture2, .width = myTexture2->w, .height = myTexture2->h});

    // test image 3
    m_transforms.addComponent(2, {.x = 400, .y = 230});
    m_sprites.addComponent(2, {.texture = myTexture2, .width = myTexture2->w, .height = myTexture2->h});
}
