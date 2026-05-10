#include "SceneBase2D.h"
#include "GameBase2D.h"
#include "Actor/GameObject.h"
#include "System/Physic/PhysicManager2D.h"

Engine::SceneBase2D::SceneBase2D(GameBase2D* gameBase) : SceneBase(gameBase) {
}

bool Engine::SceneBase2D::init() {
    if (!SceneBase::init()) return false;
    if (!gameBase_) return false;
    return true;
}

void Engine::SceneBase2D::update(double deltaTime) {
    for (auto& [_, gameObject] : gameObjects_) {
        if (gameObject->isActive() && gameObject->isTickEnable()) {
            gameObject->update(deltaTime);
        }
    }
    Engine::System::PhysicManager2D::getInstance().update(deltaTime);
}

void Engine::SceneBase2D::render() {
    for (auto& [_, gameObject] : gameObjects_) {
        gameObject->render();
    }
}

void Engine::SceneBase2D::destroy() {
    for (auto& [_, gameObject] : gameObjects_) {
        gameObject->destroy();
    }
    Engine::System::PhysicManager2D::getInstance().clear();
}

Engine::GameBase2D* Engine::SceneBase2D::getGame2D() {
    return static_cast<GameBase2D*>(gameBase_);
}