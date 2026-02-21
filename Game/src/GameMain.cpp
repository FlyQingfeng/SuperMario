#include "Engine.h"
#include "Game/Game.h"

int main() {
    // ============ 初始化引擎 ============
    if (!Engine::initialize("Super Mario", 1200, 600)) {
        return -1;
    }

    Engine::setTargetFPS(60);

    // ============ 初始化游戏 ============
    Game::SuperMarioGame game;
    if (!game.initialize()) {
        Engine::shutdown();
        return -1;
    }

    // ============ 游戏主循环 ============
    float lastTime = 0.0f;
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


        float currentTime = GetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;
    }

    // ============ 清理 ============
    game.shutdown();
    Engine::shutdown();

    return 0;
}