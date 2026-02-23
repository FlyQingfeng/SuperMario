//
// Created by Administrator on 2026/2/19.
//

#include "GameLevel.h"

#include "Entities/Player/Player.h"
#include "Utils/Util.h"
#include "res.h"
#include "Entities/SceneObject.h"

GameLevel::GameLevel(Engine::GameBase *gameBase, Engine::Json::JsonObject json) : SceneBase(gameBase) {
    level_json_ = json;
}

bool GameLevel::init() {
    if (level_json_.isNull()) {
        return false;
    }
    loadGameObjectForJson();

    ENGINE_LOG_DEBUG("关卡初始化完成 ");
    return true;
}

void GameLevel::update(double deltaTime) {
    SceneBase::update(deltaTime);
    static float i = 0;
    float x = i + 5* deltaTime ;
    getGame()->getCamera2D().SetTarget({x,0});
}

void GameLevel::render() {
    tilesetTexture_->Draw(RVector2{0,0},0, Res::SCALE, WHITE);
    DrawText("abcdef",100,0, 20, BLACK);
    SceneBase::render();
}

void GameLevel::destroy() {
    SceneBase::destroy();
}

GameLevel::~GameLevel() {
}

Game::SuperMarioGame * GameLevel::getGame() {
    return dynamic_cast<Game::SuperMarioGame*>(SceneBase::getGame());
}

void GameLevel::loadGameObjectForJson() {
    std::string image_name = level_json_.get("image_name").asString();

    tilesetTexture_ = Engine::AssetManager::instance().loadTexture(image_name+".png");

    loadGameObjectsForJson<SceneObject>("ground",level_json_);
    loadGameObjectsForJson<SceneObject>("pipe",level_json_);
    loadGameObjectsForJson<SceneObject>("step",level_json_);
    loadGameObjectsForJson<SceneObject>("checkpoint",level_json_);

    //加载玩家
    player_ = createGameObject<Player>("player");
    player_->setPosition(100, 100);

}


