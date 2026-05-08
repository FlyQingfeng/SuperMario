//
// Created by Administrator on 2026/2/24.
//

#ifndef SUPERMARIOPROJECT_PHYSICSBODY2D_CUH
#define SUPERMARIOPROJECT_PHYSICSBODY2D_CUH
#include "SceneComponent2D.h"
#include "raylib-cpp.hpp"
#include "System/EventBus/EventBus.h"
#include "Utils/Util.h"


namespace Engine::Component2D {
    class PhysicsBody2D;
    class TransformComponent2D;

    class PhysicCollisionEvent : public System::Event {
        public:
            const PhysicsBody2D* body{};
            const PhysicsBody2D *other{};
            float penetrationX{};
            float penetrationY{};
            Engine::Util::CollisionDirection dir=Engine::Util::CollisionDirection::NONE;

            PhysicCollisionEvent() = default;

            PhysicCollisionEvent(const PhysicsBody2D * physics_body_2d, const PhysicsBody2D * other, float penetration_x, float penetration_y, Util::CollisionDirection dir)
                : body(physics_body_2d), other(other), penetrationX(penetration_x), penetrationY(penetration_y), dir(dir)
            {

            }
    };

    // 碰撞层类型（位掩码，支持最多32层）
    using CollisionLayer = uint32_t;

    // 预定义碰撞层
    namespace CollisionLayers {
        const CollisionLayer NONE      = 0;
        const CollisionLayer PLAYER    = 1 << 0;   // 玩家层
        const CollisionLayer ENEMY     = 1 << 1;   // 敌层级
        const CollisionLayer SCENE     = 1 << 2;   // 场景层（地面、墙壁等）
        const CollisionLayer POWERUP   = 1 << 3;   // 道具层（蘑菇、星星等）
        const CollisionLayer PROJECTILE= 1 << 4;   // 投射物层（火球等）
        const CollisionLayer ALL       = 0xFFFFFFFF; // 所有层
    }

    class PhysicsBody2D : public SceneComponent2D {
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

        const RVector2& getVelocity() const { return velocity_; }
        const RVector2& getAcceleration() const { return acceleration_; }
        float getMass() const { return mass_; }
        bool getIsStatic() const { return isStatic_; }

        void setBounds(RRectangle rect);
        RRectangle getBounds() const;
        RRectangle getWorldBounds() const;

        // 碰撞层设置
        void setCollisionLayer(CollisionLayer layer) { collisionLayer_ = layer; }
        void setCollisionMask(CollisionLayer mask) { collisionMask_ = mask; }
        CollisionLayer getCollisionLayer() const { return collisionLayer_; }
        CollisionLayer getCollisionMask() const { return collisionMask_; }
        
        // 检查是否与另一物体碰撞
        bool canCollideWith(const PhysicsBody2D* other) const;

        //碰撞
        bool checkCollision(const PhysicsBody2D* other) const;
        Engine::Util::CollisionDirection collisionHandle(const PhysicsBody2D *other,float &penetrationX, float &penetrationY);

        void onAdd() override;

        void onRemove() override;

    private:
        RRectangle rect_;
        RVector2 velocity_;
        RVector2 acceleration_;
        RVector2 totalForce_;
        float mass_;
        bool isStatic_;
        float friction_;
        
        // 碰撞层相关
        CollisionLayer collisionLayer_ = CollisionLayers::ALL;    // 自身所在层
        CollisionLayer collisionMask_ = CollisionLayers::ALL;     // 可以碰撞的层
    };
} // Engine

#endif //SUPERMARIOPROJECT_PHYSICSBODY2D_CUH