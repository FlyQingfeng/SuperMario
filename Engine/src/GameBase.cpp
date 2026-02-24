//
// Created by Administrator on 2026/2/21.
//

#include "GameBase.h"
#include "../libs/raylib-cpp/include/raylib-cpp.hpp"
#include "Scene/SceneBase.h"
#include "Utils/AssetManager/AssetManager.h"

Engine::GameBase & Engine::GameBase::instance() {
    static GameBase instance;
    return instance;
}

Engine::GameBase::GameBase() {
}

Engine::GameBase::~GameBase() {
}

bool Engine::GameBase::initialize() {
    loadAssets();
    return true;
}

void Engine::GameBase::update(float deltaTime) {
    if (currenScenes_) {
        currenScenes_->update(deltaTime);
    }
}

void Engine::GameBase::render() {
    ClearBackground(SKYBLUE);
    if (currenScenes_) {
        currenScenes_->render();
    }
}

void Engine::GameBase::renderUi() {
}

void Engine::GameBase::shutdown() {
    if (currenScenes_) {
        currenScenes_->destroy();
    }
}


void Engine::GameBase::loadAssets() {
}

Ref<Engine::SceneBase> Engine::GameBase::loadLevel(const std::string &name) {
    return nullptr;
}
