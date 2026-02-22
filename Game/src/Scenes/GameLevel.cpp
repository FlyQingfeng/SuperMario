//
// Created by Administrator on 2026/2/19.
//

#include "GameLevel.h"

#include "Entities/Player/Player.h"
#include "Physic/2D/Collider2D.h"
#include "Utils/Util.h"
#include "res.h"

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
    getGame()->getCamera2D().setPostion({x,0});
}

void GameLevel::render() {
    DrawTextureEx(tilesetTexture_, Vector2{0, 0}, 0, Res::SCALE, WHITE);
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
    // std::string image_path = Res::IMG_PATH + "/" + image_name + ".png";
    // ENGINE_LOG_DEBUG("图片路径： {}",image_path);
    // Image image = LoadImage(image_path.c_str());
    // tilesetTexture_ = LoadTextureFromImage(image);

    tilesetTexture_ = *Engine::AssetManager::instance().loadTexture(image_name+".png").get();

    loadGameObjectsForJson<Engine::Sprite>("ground",level_json_);
    loadGameObjectsForJson<Engine::Sprite>("pipe",level_json_);
    loadGameObjectsForJson<Engine::Sprite>("step",level_json_);
    loadGameObjectsForJson<Engine::Sprite>("checkpoint",level_json_);
    // loadGameObjectsForJson<Engine::Sprite>("brick",level_json_);

    //加载玩家
    player_ = createGameObject<Player>("player");
    player_->setPosition(100, 100);

}


