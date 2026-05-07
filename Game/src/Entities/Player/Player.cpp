//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

#include "PlayerAnimationStateMachine.h"
#include "res.h"
#include "Component/GravityComponent.h"
#include "Component/PhysicsBody2D.h"
#include "Component/Transform2D.h"
#include "Game/Game.h"
#include "Utils/AssetManager/AssetManager.h"

bool Player::checkCollision(const Engine::Sprite *other) const {
    return Sprite::checkCollision(other);
}

// 碰撞方向枚举
enum class CollisionDirection {
    NONE,
    TOP,
    BOTTOM,
    LEFT,
    RIGHT
};

// 计算碰撞分离量和方向
static CollisionDirection calculateCollisionResponse(RRectangle a, RRectangle b,
                                                     float& penetrationX, float& penetrationY) {
    // 计算中心点
    float aCenterX = a.x + a.width / 2;
    float aCenterY = a.y + a.height / 2;
    float bCenterX = b.x + b.width / 2;
    float bCenterY = b.y + b.height / 2;

    // 计算重叠
    float dx = (bCenterX - aCenterX);
    float dy = (bCenterY - aCenterY);

    float overlapX = (a.width / 2 + b.width / 2) - abs(dx);
    float overlapY = (a.height / 2 + b.height / 2) - abs(dy);

    penetrationX = overlapX;
    penetrationY = overlapY;

    // 确定碰撞方向（选择重叠最小的轴）
    if (overlapX < overlapY) {
        // dx > 0 表示 other 在玩家右边，玩家撞到了 other 的左侧，即玩家的右侧碰撞
        // dx < 0 表示 other 在玩家左边，玩家撞到了 other 的右侧，即玩家的左侧碰撞
        return (dx > 0) ? CollisionDirection::RIGHT : CollisionDirection::LEFT;
    } else {
        // dy > 0 表示 other 在玩家上边，玩家撞到了 other 的底部，即玩家的顶部碰撞
        // dy < 0 表示 other 在玩家下边，玩家撞到了 other 的顶部，即玩家的底部碰撞
        return (dy > 0) ? CollisionDirection::TOP : CollisionDirection::BOTTOM;
    }
}

void Player::collisionHandle(const Engine::Sprite *other) {
    if (!other) return;

    RRectangle collision_box = getBounds();
    RRectangle other_collision_box = other->getBounds();

    float penetrationX = 0, penetrationY = 0;
    CollisionDirection dir = calculateCollisionResponse(collision_box, other_collision_box, penetrationX, penetrationY);

    has_collision_ = true;


    // 根据碰撞方向进行响应
    switch (dir) {
        case CollisionDirection::TOP: {
            // 从上方碰撞 - 玩家踩到地面（砖块顶部）
            getTransform()->translate(0, -penetrationY);
            // 停止垂直速度
            RVector2 vel = getPhysicsBodyComponent()->getVelocity();
            getPhysicsBodyComponent()->setVelocity(RVector2{vel.x, 0});
            stopJump();
            is_grounded_ = true;
            // ENGINE_LOG_DEBUG("TOP碰撞修正: {}, 玩家新位置Y: {}", -penetrationY, getTransform()->getPosition().y);
            break;
        }
        case CollisionDirection::BOTTOM: {
            // 从下方碰撞 - 玩家撞到砖块底部（头顶撞墙）
            getTransform()->translate(0, penetrationY);
            RVector2 vel = getPhysicsBodyComponent()->getVelocity();
            getPhysicsBodyComponent()->setVelocity(RVector2{vel.x, 0});
            // ENGINE_LOG_DEBUG("BOTTOM碰撞修正: {}", penetrationY);
            break;
        }
        case CollisionDirection::LEFT: {
            // 从左侧碰撞 - 玩家撞到砖块右侧
            getTransform()->translate(penetrationX, 0);
            RVector2 vel = getPhysicsBodyComponent()->getVelocity();
            getPhysicsBodyComponent()->setVelocity(RVector2{0, vel.y});
            // ENGINE_LOG_DEBUG("LEFT碰撞修正: {}", penetrationX);
            break;
        }
        case CollisionDirection::RIGHT: {
            // 从右侧碰撞 - 玩家撞到砖块左侧
            getTransform()->translate(-penetrationX, 0);
            RVector2 vel = getPhysicsBodyComponent()->getVelocity();
            getPhysicsBodyComponent()->setVelocity(RVector2{0, vel.y});
            // ENGINE_LOG_DEBUG("RIGHT碰撞修正: {}", -penetrationX);
            break;
        }
        default:
            break;
    }
}


Player::Player(RVector2 pos, RVector2 size, RVector2 scale, float rotation, RColor color)
    : Sprite(pos, size, scale, rotation, color)
{
}

Player::Player()
    : Sprite()
{
    size_=RVector2{32,64};
    animationStateMachine_=std::make_unique<PlayerAnimationStateMachine>(this,PlayerAnimationStateType::IDLE);
}

bool Player::init() {
    Sprite::init();
    //配置2d刚体
    auto physics_body = std::make_shared<Engine::Component2D::PhysicsBody2D>();
    // physics_body->setMass(100000.f);
    physics_body->setIsStatic(false);
    physics_body->setVelocity(RVector2{0,0});
    if (addComponent(physics_body)) {
        physics_body_component_=getComponent<Engine::Component2D::PhysicsBody2D>();
    }
    auto gravity_comp = std::make_shared<Engine::Component2D::GravityComponent>();
    gravity_comp->setGravityScale(1.0f);
    if (addComponent(gravity_comp)) {
        gravity_component_=getComponent<Engine::Component2D::GravityComponent>();
    }

    addState(PlayerStateType::Normal);
    addState(PlayerStateType::Adult);
    switchAnimationState(PlayerAnimationStateType::IDLE);
    return true;
}

void Player::update(float deltaTime) {
    Sprite::update(deltaTime);
    keyControlHandle(deltaTime);
    animationStateMachine_->update(deltaTime);
}

void Player::render() {
    // Sprite::render();
    //绘制玩家坐标为中心的矩形范围
    DrawRectangleLinesEx(getBounds(), 1, YELLOW);

    //精灵图从角色左下角开始画保证贴合碰撞框底部
    RVector2 player_sprite_game_size{player_texture_rect_.width*2,player_texture_rect_.height*2};
    RVector2 pos=getPosition();
    RRectangle sprite_rect={pos.x-player_sprite_game_size.x/2,pos.y - player_sprite_game_size.y + getBounds().height/2,player_sprite_game_size.x,player_sprite_game_size.y};
    RRectangle source_rect={player_texture_rect_.x+80,player_texture_rect_.y,player_texture_rect_.width,player_texture_rect_.height};

    DrawPaper2D(source_rect,sprite_rect,RVector2{0,0});
    Game::SuperMarioGame::instance().getCamera2D().BeginUIMode();
    raylib::DrawText(std::format("pos:({},{})",getTransform()->getPosition().x,getTransform()->getPosition().y),10,10,20,WHITE);
    float vx = getPhysicsBodyComponent()->getVelocity().x;
    float vy = getPhysicsBodyComponent()->getVelocity().y;
    raylib::DrawText(std::format("speed:({},{})",vx,vy),10,30,20,WHITE);
    raylib::DrawText(std::format("state:{}",(int)animationStateMachine_->getCurrentStateType()),10,50,20,WHITE);
    Game::SuperMarioGame::instance().getCamera2D().EndUIMode();
}

void Player::destroy() {
    Sprite::destroy();
}

Player::~Player() {
}

Ref<const RTexture>  Player::loadPaper2D() {
    Sprite::loadPaper2D();
    auto texture = Engine::AssetManager::instance().loadTexture("mario_bros.png");
    return texture;
}

void Player::shoot() {
    if (!hasState(PlayerStateType::Fire) || !hasState(PlayerStateType::Adult)) return;

}

void Player::keyControlHandle(float deltaTime) {
    if (IsKeyPressed(KEY_F)) {
        switchAnimationState(PlayerAnimationStateType::SHOOT);
    }
    if (IsKeyDown(KEY_SPACE)) {
        jump();
    }
    float speed=10000;
    RVector2 move_input={0,0};
    if (IsKeyDown(KEY_A)) {
        setFlipX(true);
        move_input.x = -speed;
    }else if ( IsKeyDown(KEY_D)) {
        setFlipX(false);
        move_input.x = speed;
    }
    if (IsKeyDown(KEY_W)) {
        move_input.y = -speed;
    }else if (IsKeyDown(KEY_S)) {
        move_input.y = speed;
    }
    addMoveInput(move_input);
}

bool Player::isMutex(PlayerStateFlag flag, PlayerStateFlag add_flag_value) {
    for (const auto& mutex_rule : mutex_list_) {
        PlayerStateFlag flag1_value = static_cast<PlayerStateFlag>(mutex_rule.flag1);
        PlayerStateFlag flag2_value = static_cast<PlayerStateFlag>(mutex_rule.flag2);

        bool flag_has_f1 = (flag & flag1_value) != 0;
        bool flag_has_f2 = (flag & flag2_value) != 0;
        bool adding_f1 = (add_flag_value & flag1_value) !=0;
        bool adding_f2 = (add_flag_value & flag2_value) !=0;

        if ((flag_has_f1 && adding_f2) || (flag_has_f2 && adding_f1)) {
            return true;
        }
    }
    return false;
}

void Player::onUpdateState(PlayerStateType state) {
    if (player_size_map_.find(state) == player_size_map_.end()) return;
    Vector2 new_size = player_size_map_[state];
    setSize(new_size.x,new_size.y);
}

bool Player::onAddState(PlayerStateType state) {
    if (isMutex(state_flag_, static_cast<PlayerStateFlag>(state))) {
        return false;
    }
    return true;
}

bool Player::onRemoveState(PlayerStateType state) {
    return true;
}

void Player::switchAnimationState(PlayerAnimationStateType state) {
    animationStateMachine_->changeState(state);
}

void Player::addMoveInput(RVector2 input) {
    if (input.x == 0 && input.y == 0) return;
    has_move_input=true;
    // getPhysicsBodyComponent()->setVelocity(input);
    getPhysicsBodyComponent()->applyForce(input);
}



void Player::jump() {
    if (!is_grounded_) return;
    // getGravityComponent()->setEnabled(false);
    getPhysicsBodyComponent()->applyForce(RVector2{0, -2000});
    is_grounded_ = false;
    switchAnimationState(PlayerAnimationStateType::JUMP);
}

void Player::stopJump() {

    // getGravityComponent()->setEnabled(true);
    switchAnimationState(PlayerAnimationStateType::IDLE);
}

