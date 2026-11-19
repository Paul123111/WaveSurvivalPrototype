#include <functional>
#include <memory>
#include <gtest/gtest.h>
#include <../resource/textureManager.h>
#include <system/renderSystem.h>

TEST(SystemRendererTest, ConstructorTest) {
    auto window = SDL_CreateWindow("TestWindow", 800, 480, 0);
    auto renderer = std::unique_ptr<SDL_Renderer, std::function<void(SDL_Renderer *)>>(
            SDL_CreateRenderer(window, NULL),
            SDL_DestroyRenderer
    );
    RenderSystem systemRenderer;
}
