//
// Created by Administrator on 2026/2/19.
//

#include "SceneBase.h"
#include "Actor/GameObject.h"
#include "Actor/Actor.h"
#include "GameBase.h"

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
    gameObjects_[name] = obj;
    return obj;
}

bool Engine::SceneBase::destroyGameObject(const std::string &name) {
    if (gameObjects_.find(name) != gameObjects_.end()) {
        auto obj = gameObjects_[name];
        std::string type_str = obj->getTypeName().data();
        if (gameObjectTypeNumMap_.find(type_str) != gameObjectTypeNumMap_.end()) {
            gameObjectTypeNumMap_[type_str] --;
            if (gameObjectTypeNumMap_[type_str] <= 0) {
                gameObjectTypeNumMap_.erase(type_str);
            }
        }
        obj->destroy();
        gameObjects_.erase(name);
        return true;
    }
}

bool Engine::SceneBase::destroyGameObject(Ref<GameObject> obj) {
    std::string name = obj->getName();
    return destroyGameObject(name);
}

Engine::SceneBase::SceneBase(Engine::GameBase *gameBase) {
    gameBase_ = gameBase;
}

bool Engine::SceneBase::init() {
    if (!gameBase_) return false;
    return true;
}

void Engine::SceneBase::update(double deltaTime) {
    for (auto& [_,gameObject] : gameObjects_) {
        if (gameObject->isActive()) {
            gameObject->update(deltaTime);
        }
    }
}

void Engine::SceneBase::render() {
    for (auto& [_,gameObject] : gameObjects_) {
        gameObject->render();
    }
}

void Engine::SceneBase::destroy() {
    for (auto& [_,gameObject] : gameObjects_) {
        gameObject->destroy();
    }
}

Engine::SceneBase::~SceneBase() {
}

int Engine::SceneBase::getGameObjectNum() {
    return  gameObjects_.size();
}

int Engine::SceneBase::getGameObjectNum(const std::string &type_name) {
    int num = 0;
    if (gameObjectTypeNumMap_.find(type_name) != gameObjectTypeNumMap_.end()) {
        num = gameObjectTypeNumMap_[type_name];
    }
    return num;
}

Engine::GameBase * Engine::SceneBase::getGame() {
    return gameBase_;
}

