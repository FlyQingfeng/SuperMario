//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

#include "PlayerAnimationStateMachine.h"
#include "res.h"
#include "Component/GravityComponent.h"
#include "Component/PhysicsBody2D.h"
#include "Component/TransformComponent2D.h"
#include "Game/Game.h"
#include "Utils/AssetManager/AssetManager.h"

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
    
    // 初始时玩家在地面上
    is_grounded_ = true;
    
    //配置2d刚体
    auto physics_body = std::make_shared<Engine::Component2D::PhysicsBody2D>();
    physics_body->setCollisionLayer(Engine::Component2D::CollisionLayers::PLAYER);
    physics_body->setCollisionMask(Engine::Component2D::CollisionLayers::SCENE);
    physics_body->setPosition(size_/-2.0);
    physics_body->setBounds(RRectangle{0,0,size_.x,size_.y});
    physics_body->setIsStatic(false);
    physics_body->setVelocity(RVector2{0,0});
    if (addComponent(physics_body)) {
        physics_body_component_=getComponent<Engine::Component2D::PhysicsBody2D>();
        Engine::System::EventBus::instance().subscribe<Engine::Component2D::PhysicCollisionEvent>([&](const Engine::Component2D::PhysicCollisionEvent& event) {
            this->onCollision(event);
        });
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
    // 先处理输入（设置速度等），但这些设置会在组件更新时被覆盖
    keyControlHandle(deltaTime);

    // 更新组件
    Sprite::update(deltaTime);
    
    // 按住跳跃延长上升
    if (is_jumping_ && is_jump_held_) {
        jump_hold_timer_ += deltaTime;
        ENGINE_LOG_DEBUG("jump_hold_timer_={}",jump_hold_timer_)
        if (jump_hold_timer_ >= MAX_JUMP_HOLD_TIME) {
            stopJump();
            is_jump_held_ = false;
            jump_hold_timer_ = 0;
            // ENGINE_LOG_DEBUG("stopJump")
        }
    }

    // 落地重置状态
    if (is_grounded_) {

        is_jumping_ = false;
        is_jump_held_ = false;
    }
    
    animationStateMachine_->update(deltaTime);

}

void Player::render() {
    Sprite::render();
    //绘制玩家坐标为中心的矩形范围
    // DrawRectangleLinesEx(getBounds(), 1, YELLOW);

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
    
    // 跳跃：使用 IsKeyPressed 只在按下时触发一次
    if (IsKeyPressed(KEY_SPACE)) {
        is_jump_held_ = true;
        jump();
    }
    
    // 松开空格键时停止跳跃（实现"按住跳更高"）
    if (IsKeyReleased(KEY_SPACE)) {
        is_jump_held_ = false;
        stopJump();
    }
    
    float speed=1000;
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

    ENGINE_LOG_DEBUG("跳跃")

    // 设置跳跃状态
    is_jumping_ = true;
    jump_hold_timer_ = 0.0f;
    is_grounded_ = false;
    
    // 设置初始跳跃速度（直接设置速度比 applyForce 更精确）
    RVector2 currentVel = getPhysicsBodyComponent()->getVelocity();
    getPhysicsBodyComponent()->setVelocity(RVector2{currentVel.x, JUMP_VELOCITY});
    // 开始跳跃时使用较轻的重力（按住键时）
    getGravityComponent()->setGravityScale(JUMPING_GRAVITY_SCALE);
    switchAnimationState(PlayerAnimationStateType::JUMP);
}

void Player::stopJump() {
    // 只加强重力
    getGravityComponent()->setGravityScale(NORMAL_GRAVITY_SCALE);

    ENGINE_LOG_DEBUG("停止跳跃")
    // 松开按键时，把向上速度削弱一点，手感更脆
    auto vel = getPhysicsBodyComponent()->getVelocity();
    if (vel.y > 0) {
        vel.y *= 0.3f;
        getPhysicsBodyComponent()->setVelocity(vel);
    }
}

void Player::onFallGrounded() {
    switchAnimationState(PlayerAnimationStateType::IDLE);
    ENGINE_LOG_DEBUG("落地");
}

void Player::onCollision(const Engine::Component2D::PhysicCollisionEvent &event) {
    auto dir = event.dir;
    auto before_vel = event.before_collision_vec;
    if (dir == Engine::Util::CollisionDirection::BOTTOM) {
        if (before_vel.y > 0.5f && !is_grounded_) {
            onFallGrounded();
        }
        is_grounded_ = true;
    }
    // ENGINE_LOG_DEBUG("速度:{}",before_vel.y)
}

