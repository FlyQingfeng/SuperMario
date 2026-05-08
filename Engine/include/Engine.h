//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIO_ENGINE_H
#define SUPERMARIO_ENGINE_H


// ============ 核心模块 ============
#include "Audio/AudioManager.h"
#include "Utils/FileUtils.h"
#include  "Scene/SceneBase.h"

#include "Logger.h"

// ============ 引擎版本 ============
#define ENGINE_VERSION "1.0.0"


// ============ 引擎初始化 ============
namespace Engine {
    struct WindowInfo {
        int width;
        int height;
        std::string title;
    };
    struct EngineInfo {
        std::string version=ENGINE_VERSION;
        WindowInfo window;
    };

    class GameEngine {
    public:
        static GameEngine& getEngine();
        ~GameEngine()= default;

        static bool initialize(const char* title, int width, int height);
        static void shutdown();
        static void update();
        static void beginDraw();
        static void endDraw();
        static void setTargetFPS(int fps);
        static float getDeltaTime();
        static int getScreenWidth();
        static int getScreenHeight();
    };


    // 初始化引擎
    bool initialize(const char* title, int width, int height);

    // 关闭引擎
    void shutdown();

    // 是否应该关闭
    bool shouldClose();

    // 每帧调用
    void update();

    // 开始绘制
    void beginDraw();

    // 结束绘制
    void endDraw();

    // 设置目标帧率
    void setTargetFPS(int fps);

    // 获取 deltaTime
    float getDeltaTime();

    // 获取屏幕宽度
    int getScreenWidth();

    // 获取屏幕高度
    int getScreenHeight();

}

// ============ 便捷导入 ============
// 音频
using Engine::AudioManager;

// 工具
using Engine::FileUtils;

// 场景
using Engine::SceneBase;

using namespace Engine::Json;

#include "Utils/JsonCpp/JsonWrapper.h"
#include "raylib-cpp.hpp"

#include "DefType.h"

#include "GameBase.h"

using Engine::GameBase;

#include "Utils/AssetManager/AssetManager.h"
#include "Utils/AssetManager/AssetRegistry.h"

//状态机
#include "System/StateMachine/StateMachineBase.h"
#include "System/StateMachine/SpriteState.h"

#include "System/Animation/SpriteAnimation.h"


//actor类型
#include "Actor/GameObject.h"
#include "Actor/Actor.h"
#include "Actor/Sprite.h"

#include "Transform2D.h"

#include "System/Physic/PhysicManager2D.h"

#endif //SUPERMARIO_ENGINE_H