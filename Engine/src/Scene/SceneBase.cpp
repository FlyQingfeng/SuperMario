//
// Created by Administrator on 2026/2/19.
//

#include "SceneBase.h"
#include "Actor/GameObject.h"
#include "Actor/Actor.h"

Ref<Engine::GameObject> Engine::SceneBase::createGameObjectByType(const std::string &type_name)  {
    //如果已经有该名字的物体
    Ref<GameObject> obj = ClassFactory<GameObject>::Instance().Create(type_name);
    if (!obj) {
        return nullptr;
    }
    obj->init();
    if (gameObjectTypeNumMap_.find(type_name)==gameObjectTypeNumMap_.end()) {
        gameObjectTypeNumMap_[type_name]=0;
    }
    gameObjectTypeNumMap_[type_name]++;
    std::string name = type_name + std::to_string(gameObjectTypeNumMap_[type_name]);
    obj->setName(name);
    gamObjects_[name] = obj;
    return obj;
}

bool Engine::SceneBase::destroyGameObject(const std::string &name) {
    if (gamObjects_.find(name) != gamObjects_.end()) {
        auto obj = gamObjects_[name];
        std::string type_str = obj->getTypeName().data();
        if (gameObjectTypeNumMap_.find(type_str) != gameObjectTypeNumMap_.end()) {
            gameObjectTypeNumMap_[type_str] --;
            if (gameObjectTypeNumMap_[type_str] <= 0) {
                gameObjectTypeNumMap_.erase(type_str);
            }
        }
        obj->destroy();
        gamObjects_.erase(name);
        return true;
    }
    return false;
}

bool Engine::SceneBase::destroyGameObject(Ref<GameObject> obj) {
    std::string name = obj->getName();
    return destroyGameObject(name);
}

bool Engine::SceneBase::init() {
    player_= createGameObject<Actor>("Player",Vector2{100, 100});
    return true;
}

void Engine::SceneBase::update(double deltaTime) {
}

void Engine::SceneBase::render() {
}

void Engine::SceneBase::destroy() {
}

Engine::SceneBase::~SceneBase() {
}

int Engine::SceneBase::getGameObjectNum() {
    return  gamObjects_.size();
}

int Engine::SceneBase::getGameObjectNum(const std::string &type_name) {
    int num = 0;
    if (gameObjectTypeNumMap_.find(type_name) != gameObjectTypeNumMap_.end()) {
        num = gameObjectTypeNumMap_[type_name];
    }
    return num;
}

