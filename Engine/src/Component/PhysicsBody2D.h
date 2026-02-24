//
// Created by Administrator on 2026/2/24.
//

#ifndef SUPERMARIOPROJECT_PHYSICSBODY2D_CUH
#define SUPERMARIOPROJECT_PHYSICSBODY2D_CUH
#include "Component.h"
#include "raylib-cpp.hpp"

namespace Engine::Component2D {
    class Transform2D;

    class PhysicsBody2D : public Component {
    public:
        DECLARE_GAMEOBJECT_COMPONENT_CLASS(PhysicsBody2D)

        PhysicsBody2D();
        ~PhysicsBody2D() override = default;

        bool init() override;
        void update(float deltaTime) override;
        void render() override;
        void destroy() override;

        void setMass(float m);// 重量
        void setIsStatic(bool is_static); // 静态
        void setFriction(float friction); // 摩擦力

        void applyForce(const RVector2& force);// 加速度
        void setVelocity(const RVector2& vel);// 速度
        void setAcceleration(const RVector2& acc);// 加速度

        const RVector2& getVelocity() const { return velocity; }
        const RVector2& getAcceleration() const { return acceleration; }
        float getMass() const { return mass; }
        bool getIsStatic() const { return isStatic; }
        Ref<Transform2D> getTransform() const { return transformRef; }

    private:
        Ref<Transform2D> transformRef;
        RVector2 velocity;
        RVector2 acceleration;
        RVector2 totalForce;
        float mass;
        bool isStatic;
        float friction;
    };
} // Engine

#endif //SUPERMARIOPROJECT_PHYSICSBODY2D_CUH