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
        GameBase::initialize();
        camera2d_=Engine::Camera2D({0,0}, 0, {0,0}, 1);
        return true;
    }

    void SuperMarioGame::update(float deltaTime) {
        GameBase::update(deltaTime);
        // 更新音乐
        Engine::AudioManager::Instance().UpdateMusic();
    }



    void SuperMarioGame::render() {
        static float x=0;
        x++;
        camera2d_.setPostion({x, 0});

        Renderer::BeginMode2D(camera2d_);
        GameBase::render();
        Renderer::EndMode2D();
        renderUi();
    }

    void SuperMarioGame::renderUi() {
        GameBase::renderUi();
        Engine::Renderer::DrawText(
            std::format("pos:{},{}", camera2d_.getPosition().x, camera2d_.getPosition().y),10,10, 20, DARKGRAY
        );
        int offset_y=50;
        Engine::Renderer::DrawText(
            "1   PLAYER GAME",
            Engine::getScreenWidth()/2 - MeasureText("Super Mario", 20)/2, Engine::getScreenHeight()/2 - 20+offset_y, 20, DARKGRAY
        );
        Engine::Renderer::DrawText(
            "2   PLAYER GAME",
            Engine::getScreenWidth()/2 - MeasureText("Super Mario", 20)/2, Engine::getScreenHeight()/2 - 20+offset_y+40, 20, DARKGRAY
        );

    }

    void SuperMarioGame::shutdown() {
        GameBase::shutdown();
        Engine::AudioManager::Instance().Shutdown();
    }

    Engine::Camera2D & SuperMarioGame::getCamera2D() {
        return camera2d_;
    }

    void SuperMarioGame::loadAssets() {
        GameBase::loadAssets();
        currenScenes_=loadLevel("level_1");
    }

    Ref<Engine::SceneBase> SuperMarioGame::loadLevel(const std::string &name) {
        std::string levelPath = std::string(ASSETS_PATH) + "/data/maps/" + name + ".json";
        ENGINE_LOG_DEBUG("关卡路径: %s",levelPath.c_str());
        if (Engine::FileUtils::Exists(levelPath)) {
            Engine::Json::JsonValue level_json = Engine::FileUtils::LoadJSON(levelPath);
            Ref<GameLevel> level = std::make_shared<GameLevel>(this,level_json.toObject());
            level ->init();
            return level;
        }else {
            ENGINE_LOG_ERROR("关卡未找到:%s", levelPath.c_str());
        }
        return nullptr;
    }
} // namespace Game