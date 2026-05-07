//
// Created by Administrator on 2026/2/24.
//

#include "PhysicsBody2D.h"

#include "Transform2D.h"

namespace Engine::Component2D {
    PhysicsBody2D::PhysicsBody2D()
        : transformRef(nullptr), velocity(0.0f, 0.0f), acceleration(0.0f, 0.0f),
          totalForce(0.0f, 0.0f), mass(1.0f), isStatic(false), friction(10.0f) {
    }

    bool PhysicsBody2D::init() {
        Component::init();
        transformRef = getGameObject()->getComponent<Transform2D>();
        if (!transformRef) {
            ENGINE_LOG_ERROR("Transform2D组件必须依赖于Transform2D组件 ")
            return false;
        }
        setActive(true);
        return true;
    }

    void PhysicsBody2D::update(float deltaTime) {
        if (isStatic || !transformRef || !deltaTime) return;

        // 将累积的力应用于加速  (F = ma => a = F/m)
        RVector2 netAcceleration = acceleration; // From setAcceleration
        netAcceleration.x += totalForce.x / mass;
        netAcceleration.y += totalForce.y / mass;

        // 施加摩擦
        if (friction > 0.0f) {
            auto frictionForce = -velocity * friction;
            netAcceleration += frictionForce / mass;
        }

        // 更新速度 (v = u + a*t)
        velocity.x += netAcceleration.x * deltaTime;
        velocity.y += netAcceleration.y * deltaTime;

        // 限制最大速度，防止穿透
        float maxSpeed = 800.0f;
        float minSpeed = 0.1f;
        float signed_x = velocity.x < 0 ? -1 : 1;
        float signed_y = velocity.y < 0 ? -1 : 1;
        if (abs(velocity.x) > maxSpeed) velocity.x = maxSpeed * signed_x;
        if (abs(velocity.x) < minSpeed) velocity.x = 0;
        if (abs(velocity.y) > maxSpeed) velocity.y = maxSpeed * signed_y;
        if (abs(velocity.y) < minSpeed) velocity.y = 0;


        // ENGINE_LOG_DEBUG("速度:{}", velocity.y)

        // 更新变换 (s = s0 + v*t)
        RVector2 newPos = transformRef->getPosition();
        newPos.x += velocity.x * deltaTime;
        newPos.y += velocity.y * deltaTime;
        transformRef->setPosition(newPos);

        // 重置
        acceleration = RVector2{0.0f, 0.0f};
        totalForce = RVector2{0.0f, 0.0f};
    }

    void PhysicsBody2D::render() {
        // ENGINE_LOG_DEBUG("绘制");
        RVector2 pos = transformRef ? transformRef->getPosition() : RVector2{0, 0};
        DrawCircleLinesV(pos, 150.0f, BLUE);
        // DrawLineV(pos, Vector2Add(pos, Vector2Scale(velocity, 0.1f)), GREEN);
    }

    void PhysicsBody2D::destroy() {
        // Cleanup if needed
    }

    void PhysicsBody2D::setMass(float m) {
        if (m <= 0.0f) {
            std::cerr << "Warning: Attempting to set mass to non-positive value." << std::endl;
            return;
        }
        mass = m;
    }

    void PhysicsBody2D::setIsStatic(bool is_static) {
        isStatic = is_static;
        if (is_static) {
            velocity = RVector2{0.0f, 0.0f};
            acceleration = RVector2{0.0f, 0.0f};
            totalForce = RVector2{0.0f, 0.0f};
        }
    }

    void PhysicsBody2D::setFriction(float f) {
        friction = f;
    }

    void PhysicsBody2D::applyForce(const RVector2& force) {
        if (isStatic) return;
        totalForce.x += force.x;
        totalForce.y += force.y;
    }

    void PhysicsBody2D::setVelocity(const RVector2& vel) {
        if (isStatic) return;
        velocity = vel;
    }

    void PhysicsBody2D::setAcceleration(const RVector2& acc) {
        if (isStatic) return;
        acceleration = acc;
    }

} // Engine