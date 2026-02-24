#include "Engine.h"
#include "Game/Game.h"

int main() {
    // ============ 初始化引擎 ============
    if (!Engine::initialize("Super Mario", 1200, 600)) {
        return -1;
    }

    Engine::setTargetFPS(60);

    // ============ 初始化游戏 ============
    Game::SuperMarioGame& game=Game::SuperMarioGame::instance();
    if (!game.initialize()) {
        Engine::shutdown();
        return -1;
    }

    // ============ 游戏主循环 ============
    auto lastTime = std::chrono::steady_clock::now();
    float deltaTime = 0.0f;
    while (!Engine::shouldClose()) {
        // 引擎更新
        Engine::update();
        // 游戏更新
        game.update(deltaTime);
        // ENGINE_LOG_DEBUG("%f", deltaTime);

        // 绘制
        Engine::beginDraw();
        game.render();
        Engine::endDraw();


        auto currentTime = std::chrono::steady_clock::now();
        deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;
    }

    // ============ 清理 ============
    game.shutdown();
    Engine::shutdown();

    return 0;
}