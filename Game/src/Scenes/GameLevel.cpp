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
    // getGame()->getCamera2D().SetTarget({0,0});

    // ENGINE_LOG_DEBUG("GameLevel::update");
    // for (auto& obj : getGameObjects<SceneObject>()) {
    //     if (player_->checkCollision(obj.get())) {
    //         player_->collisionHandle(obj.get());
    //     }
    // }

    RCamera2D& camera = getGame()->getCamera2D();
    RVector2 pos=player_->getPosition();
    if (pos.x < raylib::Window::GetWidth()/2.0f) {
        camera.SetTarget({raylib::Window::GetWidth()/2.0f,raylib::Window::GetHeight()/2.0f});
    }else {
        camera.SetTarget({pos.x,raylib::Window::GetHeight()/2.0f});
    }

}

void GameLevel::render() {
    //绘制地图
    if (tilesetTexture_) {
        tilesetTexture_->Draw(RVector2{0,0},0, Res::SCALE, WHITE);
    }
    
    SceneBase::render();

    getGame()->getCamera2D().BeginUIMode();
    raylib::DrawText(std::format("camera pos:({},{})", getGame()->getCamera2D().GetTarget().x,getGame()->getCamera2D().GetTarget().y),10,100, 20, BLACK);
    getGame()->getCamera2D().EndUIMode();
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
    if (tilesetTexture_ == nullptr) {
        ENGINE_LOG_ERROR("加载地图图片失败");
        return;
    }
    loadGameObjectsForJson<SceneObject>("ground",level_json_);
    loadGameObjectsForJson<SceneObject>("pipe",level_json_);
    loadGameObjectsForJson<SceneObject>("step",level_json_);
    // loadGameObjectsForJson<SceneObject>("checkpoint",level_json_);


    //加载玩家
    player_ = createGameObject<Player>("player");
    player_->setPosition(1040, 400);

}


