// #include "testScene.h"
//
// Scene SceneList::makeTestScene() {
//     Scene s;
//
//     s.init = [](Scene& scene, Engine& engine) {
//         auto& textureManager = engine.getTextureManager();
//         int myTextureId = textureManager.loadTextureFromFile("PrototypeTiles.png");
//         SDL_Texture* myTexture = textureManager.getTexture(myTextureId);
//         int entityId = scene.ents.CreateEntity({.x = 128, .y = 64});
//         scene.ents.sprites.addComponent(entityId, {.textureId = myTextureId, .width = myTexture->w, .height = myTexture->h});
//
//         int myTextureId2 = textureManager.loadTextureFromFile("02-potion.png");
//         SDL_Texture* myTexture2 = textureManager.getTexture(myTextureId2);
//         int entityId2 = scene.ents.CreateEntity({.x = -8, .y = 200});
//         scene.ents.sprites.addComponent(entityId2, {.textureId = myTextureId2, .width = myTexture2->w, .height = myTexture2->h});
//         int entityId3 = scene.ents.CreateEntity({.x = 400, .y = 230});
//         scene.ents.sprites.addComponent(entityId3, {.textureId = myTextureId2, .width = myTexture2->w, .height = myTexture2->h});
//     };
//
//     s.input = [](Scene& scene, Engine& engine) {
//         auto& systemInput = engine.getSystemInput();
//         systemInput.input();
//     };
//
//     s.render = [](Scene& scene, Engine& engine) {
//         auto& renderSystem = engine.getSystemRenderer();
//         renderSystem.render(scene);
//     };
//
//     return s;
// }
