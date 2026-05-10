#include "SceneBase3D.h"
#include "GameBase3D.h"
#include "Actor/GameObject.h"

Engine::SceneBase3D::SceneBase3D(GameBase3D* gameBase) : SceneBase(gameBase) {
}

bool Engine::SceneBase3D::init() {
    if (!SceneBase::init()) return false;
    if (!gameBase_) return false;
    return true;
}

void Engine::SceneBase3D::update(double deltaTime) {
    for (auto& [_, gameObject] : gameObjects_) {
        if (gameObject->isActive() && gameObject->isTickEnable()) {
            gameObject->update(deltaTime);
        }
    }
}

void Engine::SceneBase3D::render() {
    for (auto& [_, gameObject] : gameObjects_) {
        gameObject->render();
    }
}

void Engine::SceneBase3D::destroy() {
    for (auto& [_, gameObject] : gameObjects_) {
        gameObject->destroy();
    }
}

Engine::GameBase3D* Engine::SceneBase3D::getGame3D() {
    return static_cast<GameBase3D*>(gameBase_);
}