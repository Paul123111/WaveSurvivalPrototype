#include <functional>
#include <memory>
#include <gtest/gtest.h>
#include <resourceManagers.h>
#include <system/RenderSystem.h>

TEST(SystemRendererTest, ConstructorTest) {
    auto window = SDL_CreateWindow("TestWindow", 800, 480, 0);
    auto renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(window, NULL),
            SDL_DestroyRenderer
    );
    auto textureManager = TextureManager(renderer.get());
    auto systemRenderer = RenderSystem(renderer.get(), &textureManager);

    EXPECT_EQ(systemRenderer.getRenderer(), renderer.get());
    EXPECT_EQ(systemRenderer.getTextureManager(), &textureManager);
}
