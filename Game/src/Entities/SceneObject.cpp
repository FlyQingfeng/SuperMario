//
// Created by Administrator on 2026/2/23.
//

#include "SceneObject.h"

#include "Component/PhysicsBody2D.h"


bool SceneObject::init() {
    Sprite::init();
    setActive(true);
    auto physicsBody =std::make_shared<Engine::Component2D::PhysicsBody2D>();
    physicsBody->setCollisionLayer(Engine::Component2D::CollisionLayers::SCENE);
    physicsBody->setCollisionMask(Engine::Component2D::CollisionLayers::ALL);
    physicsBody->setBounds(RRectangle{0,0,getBounds().width,getBounds().height});
    physicsBody->setIsStatic(true);
    physicsBody->setVelocity(RVector2{0,0});
    if (!addComponent(physicsBody)) {
        ENGINE_LOG_ERROR("添加刚体失败：{}", name_)
        return false;
    }

    return true;
}

void SceneObject::render() {
    Sprite::render();
    // DrawRectangleLinesEx(getBounds(), 1, RED);
}

RRectangle SceneObject::getBounds() const {
    auto transform = getTransform();
    return {
        transform->getPosition().x,
         transform->getPosition().y,
        size_.x * transform->getScale().x,
        size_.y * transform->getScale().y
    };
}

void SceneObject::setSize(float width, float height) {
    Sprite::setSize(width, height);
    updatePhysicsBodyBounds();
}

void SceneObject::setSize(raylib::Vector2 size) {
    Sprite::setSize(size);
    updatePhysicsBodyBounds();
}

void SceneObject::updatePhysicsBodyBounds() {
    auto physicsBody = getComponent<Engine::Component2D::PhysicsBody2D>();
    if (physicsBody) {
        physicsBody->setBounds(RRectangle{0,0,getBounds().width,getBounds().height});
    }
}
