#include <functional>
#include <memory>
#include <gtest/gtest.h>
#include <resourceManagers.h>

TEST(TextureManagerTest, LoadTextureTest) {
    auto window = SDL_CreateWindow("TestWindow", 800, 480, 0);
    auto renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(window, NULL),
            SDL_DestroyRenderer
    );
    auto textureManager = TextureManager(renderer.get());

    int textureId = textureManager.loadTextureFromFile("PrototypeTiles.png");
    EXPECT_EQ(textureId, 0);
    EXPECT_EQ(textureManager.getTextureId("PrototypeTiles.png"), textureId);

    int textureIdSame = textureManager.loadTextureFromFile("PrototypeTiles.png");
    EXPECT_EQ(textureId, textureIdSame);

    int textureId2 = textureManager.loadTextureFromFile("02-potion.png");
    EXPECT_EQ(textureId2, 1);
    EXPECT_EQ(textureManager.getTextureId("02-potion.png"), textureId2);

    auto* texture = textureManager.getTexture(textureId2);
    EXPECT_EQ(texture->w, 16);
    EXPECT_EQ(texture->h, 16);
}
