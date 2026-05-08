//
// Created by Administrator on 2026/2/24.
//

#include "GravityComponent.h"
#include "PhysicsBody2D.h"

namespace Engine::Component2D {
    GravityComponent::GravityComponent()
        : targetBody_(nullptr), gravityVector_({0.0f, 980.0f}), gravityScale_(1.0f), isEnabled_(true) {
    }

    bool GravityComponent::init() {
        Component::init();
        targetBody_ = getGameObject()->getComponent<PhysicsBody2D>();
        if (!targetBody_) {
            ENGINE_LOG_ERROR("GravityComponent组件必须依赖于PhysicsBody2D组件 ")
            return false;
        }
        setActive(true);
        return true;
    }

    void GravityComponent::update(float deltaTime) {
        if (!isEnabled_ || !targetBody_) return;

        // Calculate the gravitational force: F = m * g * scale
        float mass = targetBody_->getMass();
        RVector2 gravityForce = {
            gravityVector_.x * mass * gravityScale_,
            gravityVector_.y * mass * gravityScale_
        };

        // Apply the force to the target body
        targetBody_->applyForce(gravityForce);

    }

    void GravityComponent::render() {
        // Debug: Could visualize gravity vector
    }

    void GravityComponent::destroy() {
        // Cleanup if needed
    }

    void GravityComponent::setGravity(const RVector2& gravity) {
        gravityVector_ = gravity;
    }

    void GravityComponent::setGravityScale(float scale) {
        gravityScale_ = scale;
    }

    void GravityComponent::setEnabled(bool enabled) {
        isEnabled_ = enabled;
    }

} // Engine