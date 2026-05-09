#include "GameBase2D.h"
#include "Scene/SceneBase.h"
#include "Utils/AssetManager/AssetManager.h"
#include "System/UI/UIManager.h"

namespace Engine {

GameBase2D& GameBase2D::instance() {
    static GameBase2D instance;
    return instance;
}

GameBase2D::GameBase2D() {
}

GameBase2D::~GameBase2D() {
}

bool GameBase2D::initialize() {
    GameBase::initialize();
    camera2d_ = RCamera2D(raylib::Window::GetSize() / 2, raylib::Window::GetSize() / 2, 0, 1.0f);
    return true;
}

void GameBase2D::update(float deltaTime) {
    GameBase::update(deltaTime);
    Engine::UI::UIManager::getInstance().update(deltaTime);
}

void GameBase2D::render() {
    camera2d_.BeginMode();
    ClearBackground(SKYBLUE);
    if (currenScenes_) {
        currenScenes_->render();
    }
    camera2d_.EndMode();

    camera2d_.BeginUIMode();
    renderUi();
    camera2d_.EndUIMode();
}

void GameBase2D::renderUi() {
    Engine::UI::UIManager::getInstance().render();
}

void GameBase2D::shutdown() {
    GameBase::shutdown();
}

void GameBase2D::loadAssets() {
    GameBase::loadAssets();
}

Ref<Engine::SceneBase> GameBase2D::loadLevel(const std::string& name) {
    return nullptr;
}

RCamera2D& GameBase2D::getCamera2D() {
    return camera2d_;
}

} // namespace Engine