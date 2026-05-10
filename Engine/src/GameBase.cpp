#include "GameBase.h"
#include "Scene/SceneBase.h"

Engine::GameBase& Engine::GameBase::instance() {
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
    if (currenScenes_) {
        currenScenes_->render();
    }
}

void Engine::GameBase::renderUi() {
}

void Engine::GameBase::shutdown() {
    if (currenScenes_) {
        currenScenes_->destroy();
        currenScenes_ = nullptr;
    }
}

void Engine::GameBase::loadAssets() {
}

Ref<Engine::SceneBase> Engine::GameBase::loadLevel(const std::string& name) {
    return nullptr;
}

void Engine::GameBase::setCurrentScene(Ref<SceneBase> scene) {
    if (!scene) {
        ENGINE_LOG_ERROR("scene 为空,设置失败")
        return;
    }
    if (currenScenes_) {
        currenScenes_->destroy();
    }
    currenScenes_ = scene;
    if (!currenScenes_->isInit()) {
        currenScenes_->init();
    }
}

Ref<Engine::SceneBase> Engine::GameBase::getCurrentScene() const {
    return currenScenes_;
}