//
// Created by Administrator on 2026/2/24.
//

#include "PhysicsBody2D.h"

#include "TransformComponent2D.h"
#include "System/Physic/PhysicManager2D.h"
#include "Utils/Util.h"

namespace Engine::Component2D {
    PhysicsBody2D::PhysicsBody2D()
        : rect_(0, 0, 32, 32), velocity_(0.0f, 0.0f), acceleration_(0.0f, 0.0f),
          totalForce_(0.0f, 0.0f), mass_(1.0f), isStatic_(false), friction_(10.0f) {
    }

    bool PhysicsBody2D::init() {
        SceneComponent2D::init();
        setActive(true);
        return true;
    }

    void PhysicsBody2D::update(float deltaTime) {
        SceneComponent2D::update(deltaTime);
        if (isStatic_ || !transform_component_ || !deltaTime) return;

        // 将累积的力应用于加速  (F = ma => a = F/m)
        RVector2 netAcceleration = acceleration_; // From setAcceleration
        netAcceleration.x += totalForce_.x / mass_;
        netAcceleration.y += totalForce_.y / mass_;

        // 施加摩擦（只影响水平方向，不影响垂直方向）
        if (friction_ > 0.0f) {
            auto frictionForce = RVector2{-velocity_.x * friction_, 0.0f};
            netAcceleration += frictionForce / mass_;
        }

        // 更新速度 (v = u + a*t)
        velocity_.x += netAcceleration.x * deltaTime;
        velocity_.y += netAcceleration.y * deltaTime;

        // 限制最大速度，防止穿透
        float maxSpeed = 800.0f;
        float minSpeed = 0.1f;
        float signed_x = velocity_.x < 0 ? -1 : 1;
        float signed_y = velocity_.y < 0 ? -1 : 1;
        if (abs(velocity_.x) > maxSpeed) velocity_.x = maxSpeed * signed_x;
        if (abs(velocity_.x) < minSpeed) velocity_.x = 0;
        if (abs(velocity_.y) > maxSpeed) velocity_.y = maxSpeed * signed_y;
        if (abs(velocity_.y) < minSpeed) velocity_.y = 0;


        // ENGINE_LOG_DEBUG("速度:{}", velocity.y)

        // 更新变换 (s = s0 + v*t)
        RVector2 newPos = transform_component_->getPosition();
        newPos.x += velocity_.x * deltaTime;
        newPos.y += velocity_.y * deltaTime;
        transform_component_->setPosition(newPos);

        // 重置
        acceleration_ = RVector2{0.0f, 0.0f};
        totalForce_ = RVector2{0.0f, 0.0f};
    }

    void PhysicsBody2D::render() {
        RRectangle bounds = getWorldBounds();
        DrawRectangleLinesEx(bounds, 1, YELLOW);
    }

    void PhysicsBody2D::destroy() {
        // Cleanup if needed
    }

    void PhysicsBody2D::setMass(float m) {
        if (m <= 0.0f) {
            std::cerr << "Warning: Attempting to set mass to non-positive value." << std::endl;
            return;
        }
        mass_ = m;
    }

    void PhysicsBody2D::setIsStatic(bool is_static) {
        isStatic_ = is_static;
        if (is_static) {
            velocity_ = RVector2{0.0f, 0.0f};
            acceleration_ = RVector2{0.0f, 0.0f};
            totalForce_ = RVector2{0.0f, 0.0f};
        }
    }

    void PhysicsBody2D::setFriction(float f) {
        friction_ = f;
    }

    void PhysicsBody2D::applyForce(const RVector2 &force) {
        if (isStatic_) return;
        totalForce_.x += force.x;
        totalForce_.y += force.y;
    }

    void PhysicsBody2D::setVelocity(const RVector2 &vel) {
        if (isStatic_) return;
        velocity_ = vel;
        // 清除累积的力，防止重力等在设置速度后仍影响本次设置的速度
        totalForce_ = RVector2{0.0f, 0.0f};
    }

    void PhysicsBody2D::setAcceleration(const RVector2 &acc) {
        if (isStatic_) return;
        acceleration_ = acc;
    }

    bool PhysicsBody2D::canCollideWith(const PhysicsBody2D* other) const {
        if (!other) return false;
        // 碰撞条件：对方的层在我的mask中，且我的层在对方的mask中
        return ((other->collisionLayer_ & this->collisionMask_) != 0) &&
               ((this->collisionLayer_ & other->collisionMask_) != 0);
    }

    bool PhysicsBody2D::checkCollision(const PhysicsBody2D *other) const{
        if (!other) {
            return false;
        }

        // 先检查碰撞层是否允许碰撞
        if (!canCollideWith(other)) {
            return false;
        }

        RRectangle myBounds = getWorldBounds();
        RRectangle otherBounds = other->getWorldBounds();

        return CheckCollisionRecs(myBounds, otherBounds);
    }

    Engine::Util::CollisionDirection PhysicsBody2D::collisionHandle(const PhysicsBody2D *other,float &penetrationX, float &penetrationY) {
        if (!other) return Engine::Util::CollisionDirection::NONE;
        if (isStatic_) return Engine::Util::CollisionDirection::NONE;

        RRectangle collision_box = getWorldBounds();
        RRectangle other_collision_box = other->getWorldBounds();

        // float penetrationX = 0, penetrationY = 0;
        Engine::Util::CollisionDirection dir = Engine::Util::calculateCollisionResponse(
            collision_box, other_collision_box, penetrationX, penetrationY);

        //碰撞前速度
        RVector2 before_vel = getVelocity();

        // 根据碰撞方向进行响应
        switch (dir) {
            case Engine::Util::CollisionDirection::TOP: {
                // 玩家顶部碰撞 - 头顶撞到砖块底部
                getTransformComponent()->translate(0, penetrationY);
                RVector2 vel = getVelocity();
                setVelocity(RVector2{vel.x, 0});
                break;
            }
            case Engine::Util::CollisionDirection::BOTTOM: {
                // 玩家底部碰撞 - 踩到地面（砖块顶部）
                getTransformComponent()->translate(0, -penetrationY);
                RVector2 vel = getVelocity();
                // 如果玩家正在向上跳跃（y速度为负），不重置垂直速度
                if (vel.y >= 0) {
                    setVelocity(RVector2{vel.x, 0});
                }
                break;
            }
            case Engine::Util::CollisionDirection::LEFT: {
                // 从左侧碰撞 - 玩家撞到砖块右侧
                getTransformComponent()->translate(penetrationX, 0);
                RVector2 vel = getVelocity();
                setVelocity(RVector2{0, vel.y});
                break;
            }
            case Engine::Util::CollisionDirection::RIGHT: {
                // 从右侧碰撞 - 玩家撞到砖块左侧
                getTransformComponent()->translate(-penetrationX, 0);
                RVector2 vel = getVelocity();
                setVelocity(RVector2{0, vel.y});
                break;
            }
            default:
                break;
        }
        PhysicCollisionEvent event{this,other,penetrationX,penetrationY, dir,before_vel};
        Engine::System::EventBus::instance().broadcast(event);
        // ENGINE_LOG_DEBUG("广播碰撞事件")
        return dir;
    }

    void PhysicsBody2D::onCollisionStateUpdated(bool isColliding) {
        PhysicCollisionUpdatedEvent event{isColliding};
        Engine::System::EventBus::instance().broadcast(event);
    }

    void PhysicsBody2D::onAdd() {
        SceneComponent2D::onAdd();
        Engine::System::PhysicManager2D::getInstance().addPhysicsBody(this);
    }

    void PhysicsBody2D::onRemove() {
        SceneComponent2D::onRemove();
        Engine::System::PhysicManager2D::getInstance().removePhysicsBody(this);
    }

    void PhysicsBody2D::setCollision(bool isColliding) {
        isColliding_ = isColliding;
        onCollisionStateUpdated(isColliding);
    }

    void PhysicsBody2D::setBounds(RRectangle rect) {
        rect_ = rect;
    }

    RRectangle PhysicsBody2D::getBounds() const{
        return rect_;
    }

    RRectangle PhysicsBody2D::getWorldBounds() const {
        RRectangle world_rect = rect_;
        world_rect.x += getWorldPosition().x;
        world_rect.y += getWorldPosition().y;
        return world_rect;
    }
} // Engine
