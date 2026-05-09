#include "GameBase3D.h"
#include "Scene/SceneBase.h"
#include "Utils/AssetManager/AssetManager.h"
#include "System/UI/UIManager.h"

namespace Engine {

GameBase3D& GameBase3D::instance() {
    static GameBase3D instance;
    return instance;
}

GameBase3D::GameBase3D() {
}

GameBase3D::~GameBase3D() {
}

bool GameBase3D::initialize() {
    GameBase::initialize();
    camera3d_ = RCamera3D(
        RVector3{0, 10, 10},
        RVector3{0, 0, 0},
        RVector3{0, 1, 0},
        45.0f,
        CAMERA_PERSPECTIVE
    );
    return true;
}

void GameBase3D::update(float deltaTime) {
    GameBase::update(deltaTime);
}

void GameBase3D::render() {
    camera3d_.BeginMode();
    ClearBackground(SKYBLUE);
    if (currenScenes_) {
        currenScenes_->render();
    }
    camera3d_.EndMode();
    renderUi();
}

void GameBase3D::renderUi() {
    Engine::UI::UIManager::getInstance().render();
}

void GameBase3D::shutdown() {
    GameBase::shutdown();
}

void GameBase3D::loadAssets() {
    GameBase::loadAssets();
}

Ref<Engine::SceneBase> GameBase3D::loadLevel(const std::string& name) {
    return nullptr;
}

RCamera3D& GameBase3D::getCamera3D() {
    return camera3d_;
}

} // namespace Engine