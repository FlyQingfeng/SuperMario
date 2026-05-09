//
// Created by Administrator on 2026/2/19.
//

#include "SceneBase.h"
#include "Actor/GameObject.h"
#include "Actor/Actor.h"
#include "GameBase.h"
#include "System/EventBus/EngineEvent.h"
#include "System/Physic/PhysicManager2D.h"

Ref<Engine::GameObject> Engine::SceneBase::createGameObjectByType(const std::string &type_name)  {
    //如果已经有该名字的物体
    Ref<GameObject> obj = ClassFactory<GameObject>::Instance().Create(type_name);
    if (!obj) {
        return nullptr;
    }
    obj->init();
    if (gameObjectTypeMap_.find(type_name)==gameObjectTypeMap_.end()) {
        gameObjectTypeMap_[type_name]=std::vector<Ref<Engine::GameObject>>();
    }
    gameObjectTypeMap_[type_name].push_back(obj);
    std::string name = type_name + std::to_string(gameObjectTypeMap_[type_name].size());
    obj->setName(name);
    gameObjects_[name] = obj;
    return obj;
}

bool Engine::SceneBase::destroyGameObject(const std::string &name) {
    if (gameObjects_.find(name) != gameObjects_.end()) {
        auto obj = gameObjects_[name];
        std::string type_str = obj->getTypeName().data();
        if (gameObjectTypeMap_.find(type_str) != gameObjectTypeMap_.end()) {
            //从列表移除
            gameObjectTypeMap_[type_str].erase(std::remove(gameObjectTypeMap_[type_str].begin(), gameObjectTypeMap_[type_str].end(), obj), gameObjectTypeMap_[type_str].end());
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
    isInit_ = true;
    return true;
}

void Engine::SceneBase::update(double deltaTime) {
    for (auto& [_,gameObject] : gameObjects_) {
        if (gameObject->isActive() && gameObject->isTickEnable()) {
            gameObject->update(deltaTime);
        }
    }
    Engine::System::PhysicManager2D::getInstance().update(deltaTime);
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
    Engine::System::PhysicManager2D::getInstance().clear();
}

Engine::SceneBase::~SceneBase() {
}

bool Engine::SceneBase::isInit() const {
    return isInit_;
}

int Engine::SceneBase::getGameObjectNum() {
    return  gameObjects_.size();
}

int Engine::SceneBase::getGameObjectNum(const std::string &type_name) {
    int num = 0;
    if (gameObjectTypeMap_.find(type_name) != gameObjectTypeMap_.end()) {
        num = gameObjectTypeMap_[type_name].size();
    }
    return num;
}

std::vector<Ref<Engine::GameObject>> Engine::SceneBase::getGameObjects() {
    std::vector<Ref<Engine::GameObject>> gameObjects;
    for (auto& [_,gameObject] : gameObjects_) {
        gameObjects.push_back(gameObject);
    }
    return gameObjects;
}

std::vector<Ref<Engine::GameObject>> Engine::SceneBase::getGameObjects(const std::string &type_name) {
    std::vector<Ref<Engine::GameObject>> gameObjects;
    if (gameObjectTypeMap_.find(type_name) != gameObjectTypeMap_.end()) {
        auto gameObjects_ = gameObjectTypeMap_[type_name];
    }
    return gameObjects;
}

Engine::GameBase * Engine::SceneBase::getGame() {
    return gameBase_;
}

