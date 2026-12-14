#include "Engine.h"
#include <cstdio>
#include "Game/Game.h"
#include "Game/FrameTiming.h"

#ifdef _WIN32
void configureGameInput(void *window);
#endif

int main() {
    // ============ 初始化引擎 ============
    if (!Engine::initialize("超级马里奥", 1200, 600)) {
        return -1;
    }

#ifdef _WIN32
    configureGameInput(GetWindowHandle());
#endif
    Engine::setTargetFPS(60);

    // ============ 初始化游戏 ============
    Game::SuperMarioGame game;
    if (!game.initialize()) {
        Engine::shutdown();
        return -1;
    }

    // ============ 游戏主循环 ============
    while (!Engine::shouldClose() && !game.quitting()) {
#ifdef GAME_DEBUG
        FrameTiming::current = {};
        const double frameStart = GetTime();
#endif
        // 引擎更新
        Engine::update();

        // 游戏更新
        game.update();

#ifdef GAME_DEBUG
        const double updated = GetTime();
#endif
        // 绘制
        Engine::beginDraw();
        game.render();
#ifdef GAME_DEBUG
        const double rendered = GetTime();
#endif
        Engine::endDraw();
#ifdef GAME_DEBUG
        // EndDrawing 包括交换缓冲区、限帧和窗口消息处理。只记录明显卡顿。
        const double end = GetTime();
        if (end - frameStart > .05) {
            const auto &f = FrameTiming::current;
            const double update = (updated - frameStart) * 1000;
            // 直接输出长诊断行，避免超过旧版 raylib 的日志格式缓冲区。
            std::fprintf(stderr,
                     "慢帧 %.1f ms | 更新 %.1f (输入 %.1f 物理 %.1f 粒子 %.1f 存档 %.1f 其他 %.1f)"
                     " | 绘制 %.1f | 显示及窗口消息 %.1f\n",
                     (end - frameStart) * 1000, update, f.input, f.physics - f.particles, f.particles, f.save,
                     update - f.input - f.physics - f.save, (rendered - updated) * 1000,
                     (end - rendered) * 1000);
        }
#endif
    }

    // ============ 清理 ============
    game.shutdown();
    Engine::shutdown();

    return 0;
}
