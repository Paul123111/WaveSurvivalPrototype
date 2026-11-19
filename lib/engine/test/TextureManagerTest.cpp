#include <functional>
#include <memory>
#include <gtest/gtest.h>
#include <../resource/textureManager.h>

TEST(TextureManagerTest, LoadTextureTest) {
    auto window = SDL_CreateWindow("TestWindow", 800, 480, 0);
    auto renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(window, NULL),
            SDL_DestroyRenderer
    );
    TextureManager textureManager;

    int textureId = textureManager.load(renderer.get(), "PrototypeTiles.png");
    EXPECT_EQ(textureId, 0);
    EXPECT_EQ(textureManager.getId("PrototypeTiles.png"), textureId);

    int textureIdSame = textureManager.load(renderer.get(),"PrototypeTiles.png");
    EXPECT_EQ(textureId, textureIdSame);

    int textureId2 = textureManager.load(renderer.get(),"02-potion.png");
    EXPECT_EQ(textureId2, 1);
    EXPECT_EQ(textureManager.getId("02-potion.png"), textureId2);

    auto* texture = textureManager.get(textureId2);
    EXPECT_EQ(texture->w, 16);
    EXPECT_EQ(texture->h, 16);
}
