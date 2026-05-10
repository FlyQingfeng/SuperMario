#pragma once

// ============ 核心模块 ============
#include "Audio/AudioManager.h"
#include "Utils/FileUtils.h"
#include  "Scene/SceneBase.h"
#include  "Scene/SceneBase2D.h"
#include  "Scene/SceneBase3D.h"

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
        std::string version = ENGINE_VERSION;
        WindowInfo window;
    };

    class GameEngine {
    public:
        static GameEngine& getEngine();
        ~GameEngine() = default;

        static bool initialize(const char* title, int width, int height);
        void exitGame();
        static void update();
        static void beginDraw();
        static void endDraw();
        static void setTargetFPS(int fps);
        static float getDeltaTime();
        static int getScreenWidth();
        static int getScreenHeight();
        bool windowShouldClose();
    private:
        bool window_should_close_=false;
    };

    bool initialize(const char* title, int width, int height);
    void exitGame();
    bool shouldClose();
    void update();
    void beginDraw();
    void endDraw();
    void setTargetFPS(int fps);
    float getDeltaTime();
    int getScreenWidth();
    int getScreenHeight();
}

// ============ 便捷导入 ============
using Engine::AudioManager;
using Engine::FileUtils;
using Engine::SceneBase;
using Engine::SceneBase2D;
using Engine::SceneBase3D;

using namespace Engine::Json;

#include "Utils/JsonCpp/JsonWrapper.h"
#include "raylib-cpp.hpp"

#include "DefType.h"

#include "GameBase.h"
#include "../src/GameBase2D.h"
#include "../src/GameBase3D.h"

using Engine::GameBase;
using Engine::GameBase2D;
using Engine::GameBase3D;

#include "Utils/AssetManager/AssetManager.h"
#include "Utils/AssetManager/AssetRegistry.h"

// 状态机
#include "System/StateMachine/StateMachineBase.h"
#include "System/StateMachine/SpriteState.h"

#include "System/Animation/SpriteAnimation.h"

// Actor类型
#include "Actor/GameObject.h"
#include "Actor/Actor.h"
#include "Actor/Sprite.h"

#include "Transform2D.h"

#include "System/Physic/PhysicManager2D.h"

// UI系统
#include "../src/System/UI/UIWidget.h"
#include "../src/System/UI/UILayout.h"
#include "../src/System/UI/UIBaseControls.h"
#include "../src/System/UI/UIInputControls.h"
#include "../src/System/UI/UIManager.h"