//
// Created by Administrator on 2026/2/19.
//

#include "Engine.h"
#include <format>
#include "../libs/raylib-cpp/include/raylib-cpp.hpp"
namespace Engine {
    GameEngine & GameEngine::getEngine() {
        static GameEngine instance;
        return instance;
    }

    bool GameEngine::initialize(const char *title, int width, int height) {
        ::InitWindow( width, height, title);

#ifdef ENGINE_DEBUG
        // 初始化日志系统
        Engine::Logger::getInstance().initialize("game.log", Engine::LogLevel::DEBUG);
#else
        Engine::Logger::getInstance().initialize("game.log", Engine::LogLevel::INFO);
#endif

        return true;
    }

    void GameEngine::exitGame() {
        window_should_close_ = true;
    }

    void GameEngine::update() {
    }

    void GameEngine::beginDraw() {
        ::BeginDrawing();
    }

    void GameEngine::endDraw() {
        ::EndDrawing();
    }

    void GameEngine::setTargetFPS(int fps) {
        ::SetTargetFPS(fps);
    }

    float GameEngine::getDeltaTime() {
        return ::GetFrameTime();
    }

    int GameEngine::getScreenWidth() {
        return ::GetScreenWidth();
    }

    int GameEngine::getScreenHeight() {
        return ::GetScreenHeight();
    }

    bool GameEngine::windowShouldClose() {
        return window_should_close_;
    }

    // 初始化引擎
    bool initialize(const char* title, int width, int height) {
        return GameEngine::getEngine().initialize(title, width, height);
    }

    // 关闭引擎
    void exitGame() {
        GameEngine::getEngine().exitGame();
    }

    // 是否应该关闭
    bool shouldClose() {
        return WindowShouldClose()  || GameEngine::getEngine().windowShouldClose();
    }

    // 每帧调用
    void update() {

    }

    // 开始绘制
    void beginDraw() {
        GameEngine::getEngine().beginDraw();
    }

    // 结束绘制
    void endDraw() {
        GameEngine::getEngine().endDraw();
    }

    // 设置目标帧率
    void setTargetFPS(int fps) {
        GameEngine::getEngine().setTargetFPS(fps);
    }

    // 获取 deltaTime
    float getDeltaTime() {
        return  GameEngine::getEngine().getDeltaTime();
    }

    // 获取屏幕宽度
    int getScreenWidth() {
        return GameEngine::getEngine().getScreenWidth();
    }

    // 获取屏幕高度
    int getScreenHeight() {
        return GameEngine::getEngine().getScreenHeight();
    }
}
