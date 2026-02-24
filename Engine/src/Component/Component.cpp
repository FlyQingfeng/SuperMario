//
// Created by Administrator on 2026/2/21.
//

#include "Component.h"

bool Engine::Component::init() {
    is_init_=true;
    return true;
}

void Engine::Component::update(float deltaTime) {
}

void Engine::Component::render() {
}

void Engine::Component::destroy() {
}
