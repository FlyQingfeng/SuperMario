//
// Created by Administrator on 2026/2/19.
//

#include "GameLevel.h"

#include "Entities/Player/Player.h"
#include "Utils/Util.h"


GameLevel::GameLevel(cJSON *json) {
    level_json_=json;
}

bool GameLevel::init() {
    if (!level_json_) {
        return false;
    }
    ENGINE_LOG_DEBUG("Num: %d , Player Num: %d",getGameObjectNum(),getGameObjectNum("Player"));
    Ref<Player> player = Engine::Util::GameObjectCast<Player>(createGameObjectByType("Player"));
    if (!player) {
        return false;
    }
    ENGINE_LOG_DEBUG("name: %s,type: %s",player->getName().c_str(),player->getTypeName().data());

    ENGINE_LOG_DEBUG("Num: %d , Player Num: %d",getGameObjectNum(),getGameObjectNum("Player"));
    destroyGameObject("Player1");
    ENGINE_LOG_DEBUG("Num: %d , Player Num: %d",getGameObjectNum(),getGameObjectNum("Player"));
    loadGameObjectForJson();
}

void GameLevel::update(double deltaTime) {
    SceneBase::update(deltaTime);
}

void GameLevel::render() {
    SceneBase::render();
}

void GameLevel::destroy() {
    SceneBase::destroy();
}

GameLevel::~GameLevel() {
}

void GameLevel::loadGameObjectForJson() {

}
