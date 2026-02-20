//
// Created by Administrator on 2026/2/19.
//

#include "Game.h"

#include <iostream>

#include "Scenes/GameLevel.h"

namespace Game {

    SuperMarioGame::SuperMarioGame()  {}

    SuperMarioGame::~SuperMarioGame() {}

    bool SuperMarioGame::initialize() {
        // 使用引擎的文件工具加载配置
        std::string configPath = std::string(ASSETS_PATH) + "/data/config.json";

        if (Engine::FileUtils::Exists(configPath)) {
            cJSON* config = Engine::FileUtils::LoadJSON(configPath);
            // 解析配置...
            cJSON_Delete(config);
        }

        // 使用引擎的音频管理器
        Engine::AudioManager::Instance().Initialize();
        Engine::AudioManager::Instance().LoadSound("jump",
            std::string(ASSETS_PATH) + "/audio/jump.wav");
        Engine::AudioManager::Instance().LoadMusic(
            std::string(ASSETS_PATH) + "/audio/bgm.mp3");
        Engine::AudioManager::Instance().PlayMusic();

        // 加载资源
        loadAssets();

        currenScenes_ = loadLevel("level_1");

        return true;
    }

    void SuperMarioGame::update() {
        // 更新音乐
        Engine::AudioManager::Instance().UpdateMusic();

        // 处理输入
        handleInput();

    }

    void SuperMarioGame::render() {
        // 使用引擎的渲染器
        Engine::Renderer::ClearBackground(RAYWHITE);

        // 绘制 UI
        // Renderer::DrawTexture()

        int offset_y=50;
        Engine::Renderer::DrawText(
            "1   PLAYER GAME",
            Engine::getScreenWidth()/2 - MeasureText("Super Mario", 20)/2, Engine::getScreenHeight()/2 - 20+offset_y, 20, DARKGRAY
        );
        Engine::Renderer::DrawText(
            "2   PLAYER GAME",
            Engine::getScreenWidth()/2 - MeasureText("Super Mario", 20)/2, Engine::getScreenHeight()/2 - 20+offset_y+40, 20, DARKGRAY
        );

        // std::cout << "Super Mario" << std::endl;
    }

    void SuperMarioGame::shutdown() {
        Engine::AudioManager::Instance().Shutdown();

        // 卸载资源
        UnloadTexture(playerTexture);
        UnloadTexture(tilesetTexture);
    }

    void SuperMarioGame::loadAssets() {
    }

    Ref<Engine::SceneBase> SuperMarioGame::loadLevel(const std::string &name) {
        std::string levelPath = std::string(ASSETS_PATH) + "/data/maps/" + name + ".json";
        ENGINE_LOG_DEBUG("%s",levelPath.c_str());
        if (Engine::FileUtils::Exists(levelPath)) {
            cJSON* level_json = Engine::FileUtils::LoadJSON(levelPath);

            Ref<GameLevel> level = std::make_shared<GameLevel>(level_json);
            level ->init();

            cJSON_Delete(level_json);
            return level;
        }
        return nullptr;
    }


    void SuperMarioGame::handleInput() {
        // 音量控制
        if (IsKeyPressed(KEY_UP)) {
            Engine::AudioManager::Instance().SetMasterVolume(
                Engine::AudioManager::Instance().GetMasterVolume() + 0.1f
            );
        }
        if (IsKeyPressed(KEY_DOWN)) {
            Engine::AudioManager::Instance().SetMasterVolume(
                Engine::AudioManager::Instance().GetMasterVolume() - 0.1f
            );
        }

        // 玩家输入
        if (IsKeyPressed(KEY_SPACE)) {
            Engine::AudioManager::Instance().PlaySound("jump");
        }
    }

} // namespace Game