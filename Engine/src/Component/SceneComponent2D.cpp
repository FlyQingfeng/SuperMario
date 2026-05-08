//
// Created by Administrator on 2026/5/7.
//

#include "SceneComponent2D.h"

#include "TransformComponent2D.h"

Engine::Component2D::SceneComponent2D::~SceneComponent2D() {
}

bool Engine::Component2D::SceneComponent2D::init() {
    Component::init();
    auto parent = getGameObject();
    if (!parent) {
        ENGINE_LOG_ERROR("父对象失效，初始化组件失败！！！")
        return false;
    }
    transform_component_ = parent->getComponent<TransformComponent2D>();
    if (!transform_component_) {
        ENGINE_LOG_ERROR("对象缺少TransformComponent2D组件，无法添加SceneComponent2D组件")
        return false;
    }
    return true;
}

void Engine::Component2D::SceneComponent2D::update(float deltaTime) {
    Component::update(deltaTime);
    if (!transform_component_) return;
    Transform2D transform = transform_component_->getTransform();
    world_transform_.setPosition(transform.getPosition()+transform_.getPosition());
    world_transform_.setRotation(transform.getRotation()+transform_.getRotation());
    world_transform_.setScale(transform.getScale()*transform_.getScale());
    // ENGINE_LOG_DEBUG("本地变换:{},{}", transform_.getPosition().x, transform_.getPosition().y);
}

void Engine::Component2D::SceneComponent2D::render() {
    Component::render();
}

void Engine::Component2D::SceneComponent2D::destroy() {
    Component::destroy();
}

void Engine::Component2D::SceneComponent2D::setPosition(const RVector2 &pos) {
    transform_.setPosition(pos);
}

void Engine::Component2D::SceneComponent2D::setRotation(float rot) {
    transform_.setRotation(rot);
}

void Engine::Component2D::SceneComponent2D::setScale(const RVector2 &scale) {
    transform_.setScale(scale);
}
