//
// Created by Administrator on 2026/2/19.
//

#include "Actor.h"

namespace Engine {
    bool Actor::init() {
        return GameObject::init();
    }

    void Actor::update(float deltaTime) {
        GameObject::update(deltaTime);
    }

    void Actor::render() {
        GameObject::render();
    }

    void Actor::destroy() {
        GameObject::destroy();
    }
}