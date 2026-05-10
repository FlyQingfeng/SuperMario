#include "GameLevel.h"

#include "Entities/Player/Player.h"
#include "Utils/Util.h"
#include "res.h"
#include "Entities/SceneObject.h"

GameLevel::GameLevel(Engine::GameBase2D* gameBase, Engine::Json::JsonObject json)
    : SceneBase2D(gameBase),
      level_json_(json) {
}

bool GameLevel::init() {
    if (!SceneBase2D::init()) return false;
    if (level_json_.isNull()) {
        return false;
    }
    loadGameObjectForJson();

    ENGINE_LOG_DEBUG("关卡初始化完成 ");
    return true;
}

void GameLevel::update(double deltaTime) {
    SceneBase2D::update(deltaTime);

    RCamera2D& camera = getGame2D()->getCamera2D();
    RVector2 pos = player_->getPosition();
    if (pos.x < raylib::Window::GetWidth() / 2.0f) {
        camera.SetTarget({raylib::Window::GetWidth() / 2.0f, raylib::Window::GetHeight() / 2.0f});
    } else {
        camera.SetTarget({pos.x, raylib::Window::GetHeight() / 2.0f});
    }
}

void GameLevel::render() {
    if (tilesetTexture_) {
        tilesetTexture_->Draw(RVector2{0, 0}, 0, Res::SCALE, WHITE);
    }

    SceneBase2D::render();
}

void GameLevel::destroy() {
    SceneBase2D::destroy();
}

GameLevel::~GameLevel() {
}

Game::SuperMarioGame* GameLevel::getGame() {
    return static_cast<Game::SuperMarioGame*>(gameBase_);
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