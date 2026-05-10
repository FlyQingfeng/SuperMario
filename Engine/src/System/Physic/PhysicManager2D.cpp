//
// Created by Administrator on 2026/5/8.
//

#include "PhysicManager2D.h"

Engine::System::PhysicManager2D & Engine::System::PhysicManager2D::getInstance() {
    static PhysicManager2D instance;
    return instance;
}

void Engine::System::PhysicManager2D::update(float deltaTime) {
    for (auto physicsBody : physicsBodies) {
        bool isColliding = false;
        for ( auto otherPhysicsBody : physicsBodies) {
            if (physicsBody == otherPhysicsBody) continue;
            if (physicsBody->checkCollision(otherPhysicsBody)) {
                float penetrationX=0, penetrationY=0;
                physicsBody->collisionHandle(otherPhysicsBody, penetrationX, penetrationY);
                isColliding = true;
            }
        }
        physicsBody->setCollision(isColliding);
    }
}

void Engine::System::PhysicManager2D::render() {
}

bool Engine::System::PhysicManager2D::addPhysicsBody(Engine::Component2D::PhysicsBody2D *physicsBody) {
    auto it = std::ranges::find(physicsBodies, physicsBody);
    if (it != physicsBodies.end()) return  false;
    physicsBodies.push_back(physicsBody);
    return true;
}

void Engine::System::PhysicManager2D::removePhysicsBody(Engine::Component2D::PhysicsBody2D *physicsBody) {
    auto it = std::ranges::find(physicsBodies, physicsBody);
    if (it != physicsBodies.end()) physicsBodies.erase(it);
}

void Engine::System::PhysicManager2D::clear() {
    physicsBodies.clear();
}
