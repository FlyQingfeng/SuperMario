//
// Created by Administrator on 2026/2/24.
//

#include "GravityComponent.h"
#include "PhysicsBody2D.h"

namespace Engine::Component2D {
    GravityComponent::GravityComponent()
        : targetBody(nullptr), gravityVector({0.0f, 980.0f}), gravityScale(1.0f), isEnabled_(true) {
    }

    bool GravityComponent::init() {
        Component::init();
        targetBody = getGameObject()->getComponent<PhysicsBody2D>();
        if (!targetBody) {
            ENGINE_LOG_ERROR("GravityComponent组件必须依赖于PhysicsBody2D组件 ")
            return false;
        }
        setActive(true);
        return true;
    }

    void GravityComponent::update(float deltaTime) {
        if (!isEnabled_ || !targetBody) return;

        // Calculate the gravitational force: F = m * g * scale
        float mass = targetBody->getMass();
        RVector2 gravityForce = {
            gravityVector.x * mass * gravityScale,
            gravityVector.y * mass * gravityScale
        };

        // Apply the force to the target body
        targetBody->applyForce(gravityForce);

    }

    void GravityComponent::render() {
        // Debug: Could visualize gravity vector
    }

    void GravityComponent::destroy() {
        // Cleanup if needed
    }

    void GravityComponent::setGravity(const RVector2& gravity) {
        gravityVector = gravity;
    }

    void GravityComponent::setGravityScale(float scale) {
        gravityScale = scale;
    }

    void GravityComponent::setEnabled(bool enabled) {
        isEnabled_ = enabled;
    }

} // Engine